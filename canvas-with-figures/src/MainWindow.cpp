#include "MainWindow.h"
#include "ui_MainWindow.h"

#include "figures/FigureFactory.h"
#include "figures/FigureStyle.h"

#include <QAbstractItemView>
#include <QBrush>
#include <QCheckBox>
#include <QComboBox>
#include <QColor>
#include <QEvent>
#include <QGraphicsItem>
#include <QIntValidator>
#include <QLineEdit>
#include <QList>
#include <QListWidget>
#include <QMessageBox>
#include <QMouseEvent>
#include <QPainter>
#include <QPushButton>
#include <QResizeEvent>
#include <QSignalBlocker>
#include <QSize>
#include <QStatusBar>
#include <QTimer>
#include <QTreeWidget>
#include <QTreeWidgetItem>
#include <QVariant>

#include <algorithm>
#include <limits>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

namespace {

constexpr int kCanvasWidth = 1260;
constexpr int kCanvasHeight = 557;
constexpr int kWindowWidth = 1440;
constexpr int kWindowHeight = 900;
constexpr int kMinimumWindowWidth = 1100;
constexpr int kMinimumWindowHeight = 700;
constexpr int kMoveStep = 10;
constexpr int kRotationStep = 90;
constexpr int kMinFigureSize = 10;
constexpr int kMaxFigureCount = 1000;
constexpr int kRandomCountMin = 2;
constexpr int kRandomCountMax = 20;
constexpr int kRandomOffset = 50;

int randomInt(int minimum, int maximum)
{
    if (minimum > maximum) {
        std::swap(minimum, maximum);
    }

    static std::mt19937 engine{std::random_device{}()};
    std::uniform_int_distribution<int> distribution(minimum, maximum);
    return distribution(engine);
}

bool matchesType(const Figure& figure, const std::optional<FigureType>& selectedType)
{
    return !selectedType || figure.GetFigureType() == *selectedType;
}

bool requiresEqualSides(FigureType type)
{
    return type == FigureType::Circle || type == FigureType::Square || type == FigureType::Ring;
}

void setFigureSelected(Figure& figure, bool selected)
{
    const QPen pen = selected ? FigureStyle::selectedPen() : FigureStyle::normalPen();
    const int width = selected ? FigureStyle::kSelectedPenWidth : FigureStyle::kPenWidth;
    figure.SetPen(pen, width);
    figure.Show();
}

template<typename Fn>
void forEachMatchingFigure(FigureContainer& container,
                           const std::optional<FigureType>& selectedType,
                           Fn&& fn)
{
    for (std::size_t i = 0; i < container.size(); ++i) {
        Figure& figure = container.at(i);
        if (matchesType(figure, selectedType)) {
            fn(i, figure);
        }
    }
}

void setIntegerValidator(QLineEdit* edit, int minimum, int maximum)
{
    edit->setValidator(new QIntValidator(minimum, maximum, edit));
    edit->setAlignment(Qt::AlignCenter);
    edit->setClearButtonEnabled(true);
}

bool readInteger(const QLineEdit* edit, int& value)
{
    bool ok = false;
    value = edit->text().toInt(&ok);
    return ok;
}

} // namespace

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , m_ui(std::make_unique<Ui::MainWindow>())
    , m_scene(QRectF(0, 0, kCanvasWidth, kCanvasHeight))
{
    m_ui->setupUi(this);
    setFocusPolicy(Qt::StrongFocus);

    resize(kWindowWidth, kWindowHeight);
    setMinimumSize(kMinimumWindowWidth, kMinimumWindowHeight);
    const int sidebarWidth = 400;
    m_ui->mainSplitter->setSizes({sidebarWidth, std::max(1, width() - sidebarWidth)});
    m_ui->mainSplitter->setStretchFactor(0, 0);
    m_ui->mainSplitter->setStretchFactor(1, 1);

    m_ui->graphicsView->setScene(&m_scene);
    m_ui->graphicsView->viewport()->installEventFilter(this);
    m_ui->graphicsView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_ui->graphicsView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_ui->graphicsView->setBackgroundBrush(QColor(221, 220, 212));
    m_scene.setBackgroundBrush(QColor(240, 238, 232));
    m_ui->graphicsView->setRenderHint(QPainter::Antialiasing);
    m_ui->graphicsView->setAlignment(Qt::AlignCenter);
    m_ui->figuresList->setSelectionMode(QAbstractItemView::SingleSelection);
    m_ui->figuresList->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_ui->figuresList->setUniformItemSizes(false);

    const QList<QPushButton*> iconButtons = {
        m_ui->randomCreateButton,
        m_ui->createButton,
        m_ui->deleteButton,
        m_ui->visibilityButton,
        m_ui->randomSizeButton,
        m_ui->applySizeButton,
        m_ui->rotateLeftButton,
        m_ui->rotateRightButton,
    };
    for (QPushButton* button : iconButtons) {
        button->setIconSize(QSize(18, 18));
    }

    initializeContainer();
    fillFigureTypeFilter();
    fillFigureTypeTree();
    connectUi();
    setLineEditSettings();
    onFigureTypeChanged(m_ui->figureTypeComboBox->currentIndex());

    statusBar()->showMessage(
        QStringLiteral("Холст: %1 × %2").arg(kCanvasWidth).arg(kCanvasHeight));
    scheduleCanvasFit();
}

MainWindow::~MainWindow()
{
    // Figures must be destroyed while their scene is still alive.
    m_figures.reset();
    m_ui.reset();
}

FigureContainer& MainWindow::container()
{
    return std::visit(
        [](auto& value) -> FigureContainer& { return value; },
        m_figures.value());
}

void MainWindow::fillFigureTypeFilter()
{
    auto* combo = m_ui->figureTypeComboBox;
    combo->clear();
    combo->addItem(FigureFactory::typeName(FigureType::AllFigures),
                   static_cast<int>(FigureType::AllFigures));
    for (FigureType type : FigureFactory::availableTypes()) {
        combo->addItem(FigureFactory::typeName(type), static_cast<int>(type));
    }
    combo->setCurrentIndex(0);
}

void MainWindow::fillFigureTypeTree()
{
    auto* tree = m_ui->figureTypesTree;
    tree->clear();
    tree->setSelectionMode(QAbstractItemView::SingleSelection);
    tree->setEditTriggers(QAbstractItemView::NoEditTriggers);

    auto* allItem = new QTreeWidgetItem(tree);
    allItem->setText(0, FigureFactory::typeName(FigureType::AllFigures));
    allItem->setData(0, Qt::UserRole, static_cast<int>(FigureType::AllFigures));
    allItem->setToolTip(0, QStringLiteral("Показывать все типы фигур"));

    const auto addCategory = [tree](const QString& title, const std::vector<FigureType>& types) {
        auto* category = new QTreeWidgetItem(tree);
        category->setText(0, title);
        category->setFlags(category->flags() & ~Qt::ItemIsSelectable);
        for (FigureType type : types) {
            auto* item = new QTreeWidgetItem(category);
            item->setText(0, FigureFactory::typeName(type));
            item->setData(0, Qt::UserRole, static_cast<int>(type));
            item->setToolTip(0, QStringLiteral("Выбрать тип: %1").arg(FigureFactory::typeName(type)));
        }
    };

    const auto isGeometryType = [](FigureType type) {
        return type == FigureType::Ellipse || type == FigureType::Circle
               || type == FigureType::Rectangle || type == FigureType::Square
               || type == FigureType::Line || type == FigureType::Ring;
    };
    std::vector<FigureType> geometryTypes;
    std::vector<FigureType> complexTypes;
    for (FigureType type : FigureFactory::availableTypes()) {
        if (isGeometryType(type)) {
            geometryTypes.push_back(type);
        } else {
            complexTypes.push_back(type);
        }
    }

    addCategory(QStringLiteral("Геометрия"), geometryTypes);
    addCategory(QStringLiteral("Сложные фигуры"), complexTypes);

    tree->expandAll();
    tree->setCurrentItem(allItem);
}

void MainWindow::syncFigureTypeTreeSelection(int index)
{
    if (!m_ui || index < 0) {
        return;
    }

    bool ok = false;
    const int typeValue = m_ui->figureTypeComboBox->itemData(index).toInt(&ok);
    if (!ok) {
        return;
    }

    const auto type = static_cast<FigureType>(typeValue);
    const QSignalBlocker blocker(m_ui->figureTypesTree);
    const QList<QTreeWidgetItem*> items = m_ui->figureTypesTree->findItems(
        FigureFactory::typeName(type), Qt::MatchExactly | Qt::MatchRecursive);
    for (QTreeWidgetItem* item : items) {
        bool itemOk = false;
        const int itemType = item->data(0, Qt::UserRole).toInt(&itemOk);
        if (!itemOk || itemType != typeValue) {
            continue;
        }

        if (item->parent()) {
            item->parent()->setExpanded(true);
        }
        m_ui->figureTypesTree->setCurrentItem(item);
        m_ui->figureTypesTree->scrollToItem(item);
        return;
    }
}

void MainWindow::connectUi()
{
    connect(m_ui->figureTypeComboBox,
            QOverload<int>::of(&QComboBox::currentIndexChanged),
            this,
            &MainWindow::onFigureTypeChanged);
    connect(m_ui->figureTypesTree,
            &QTreeWidget::currentItemChanged,
            this,
            [this](QTreeWidgetItem* current, QTreeWidgetItem*) {
                if (!current) {
                    return;
                }

                bool ok = false;
                const int typeValue = current->data(0, Qt::UserRole).toInt(&ok);
                if (!ok) {
                    return;
                }

                const int index = m_ui->figureTypeComboBox->findData(typeValue);
                if (index >= 0 && index != m_ui->figureTypeComboBox->currentIndex()) {
                    m_ui->figureTypeComboBox->setCurrentIndex(index);
                }
            });
    connect(m_ui->containerComboBox,
            QOverload<int>::of(&QComboBox::currentIndexChanged),
            this,
            &MainWindow::onContainerTypeChanged);
    connect(m_ui->figuresList,
            &QListWidget::currentRowChanged,
            this,
            &MainWindow::onFigureListRowChanged);
    connect(m_ui->previousFigureButton, &QPushButton::clicked, this, &MainWindow::onPreviousFigure);
    connect(m_ui->nextFigureButton, &QPushButton::clicked, this, &MainWindow::onNextFigure);
    connect(m_ui->clearSelectionButton, &QPushButton::clicked, this, &MainWindow::onClearFigureSelection);
    connect(m_ui->randomCreateButton, &QPushButton::clicked, this, &MainWindow::onRandomCreate);
    connect(m_ui->createButton, &QPushButton::clicked, this, &MainWindow::onCreate);
    connect(m_ui->deleteButton, &QPushButton::clicked, this, &MainWindow::onDeleteFigures);
    connect(m_ui->visibilityButton, &QPushButton::clicked, this, &MainWindow::onToggleVisibility);
    connect(m_ui->randomSizeButton, &QPushButton::clicked, this, &MainWindow::onRandomSize);
    connect(m_ui->applySizeButton, &QPushButton::clicked, this, &MainWindow::onApplySize);
#if QT_VERSION >= QT_VERSION_CHECK(6, 7, 0)
    connect(m_ui->checkBoxAllSize,
            &QCheckBox::checkStateChanged,
            this,
            [this](Qt::CheckState state) { onAllSizeChanged(static_cast<int>(state)); });
#else
    connect(m_ui->checkBoxAllSize, &QCheckBox::stateChanged, this, &MainWindow::onAllSizeChanged);
#endif
#if QT_VERSION >= QT_VERSION_CHECK(6, 7, 0)
    connect(m_ui->checkBoxAllRotate,
            &QCheckBox::checkStateChanged,
            this,
            [this](Qt::CheckState state) { onAllRotateChanged(static_cast<int>(state)); });
#else
    connect(m_ui->checkBoxAllRotate,
            &QCheckBox::stateChanged,
            this,
            &MainWindow::onAllRotateChanged);
#endif
    connect(m_ui->rotateLeftButton, &QPushButton::clicked, this, &MainWindow::onRotateLeft);
    connect(m_ui->rotateRightButton, &QPushButton::clicked, this, &MainWindow::onRotateRight);
}

void MainWindow::initializeContainer()
{
    m_containerIndex = m_ui->containerComboBox->currentIndex();
    if (m_containerIndex == 1) {
        m_figures.emplace(std::in_place_type<DynamicList>);
    } else {
        m_containerIndex = 0;
        m_ui->containerComboBox->setCurrentIndex(0);
        m_figures.emplace(std::in_place_type<DynamicArray>);
    }
    refreshFigureList();
}

void MainWindow::onContainerTypeChanged(int index)
{
    if (!m_figures || index == m_containerIndex) {
        return;
    }

    const bool validIndex = index == 0 || index == 1;
    if (!validIndex || !container().empty()) {
        const QSignalBlocker blocker(m_ui->containerComboBox);
        m_ui->containerComboBox->setCurrentIndex(m_containerIndex);
        if (validIndex) {
            QMessageBox::information(
                this,
                QStringLiteral("Хранилище не изменено"),
                QStringLiteral("Сначала удалите все фигуры с холста."));
        }
        return;
    }

    if (index == 0) {
        m_figures.emplace(std::in_place_type<DynamicArray>);
    } else {
        m_figures.emplace(std::in_place_type<DynamicList>);
    }
    m_containerIndex = index;
    clearFigureSelection();
    refreshFigureList();
    statusBar()->showMessage(
        QStringLiteral("Хранилище: %1").arg(m_ui->containerComboBox->currentText()), 3000);
}

void MainWindow::updateFigureCount()
{
    if (!m_figures) {
        m_ui->figureCountLabel->setText(QStringLiteral("Фигур: —"));
        return;
    }

    m_ui->figureCountLabel->setText(
        QStringLiteral("Фигур: %1").arg(static_cast<qulonglong>(container().size())));
}

void MainWindow::refreshFigureList()
{
    if (!m_ui || !m_ui->figuresList) {
        return;
    }

    {
        const QSignalBlocker blocker(m_ui->figuresList);
        m_ui->figuresList->clear();
        if (m_figures) {
            for (std::size_t index = 0; index < container().size(); ++index) {
                const Figure& figure = container().at(index);
                const QString visibility = figure.GetVisible() ? QString() : QStringLiteral("  · скрыта");
                const QString text = QStringLiteral("#%1  %2  ·  %3 × %4  ·  x %5, y %6%7")
                                         .arg(static_cast<qulonglong>(index + 1))
                                         .arg(FigureFactory::typeName(figure.GetFigureType()))
                                         .arg(figure.GetW())
                                         .arg(figure.GetH())
                                         .arg(figure.GetX())
                                         .arg(figure.GetY())
                                         .arg(visibility);
                auto* item = new QListWidgetItem(text, m_ui->figuresList);
                item->setData(Qt::UserRole, static_cast<qulonglong>(index));
                item->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable);
                item->setSizeHint(QSize(-1, 36));
                item->setToolTip(text);
            }
        }
        updateFigureListSelection();
    }
    updateFigureCount();
}

void MainWindow::updateFigureListSelection()
{
    if (!m_ui || !m_ui->figuresList) {
        return;
    }

    const std::size_t count = m_figures ? container().size() : 0;
    if (m_selectedFigureIndex && *m_selectedFigureIndex >= count) {
        m_selectedFigureIndex.reset();
    }

    const QSignalBlocker blocker(m_ui->figuresList);
    m_ui->figuresList->setCurrentRow(m_selectedFigureIndex
                                         ? static_cast<int>(*m_selectedFigureIndex)
                                         : -1);
    for (int row = 0; row < m_ui->figuresList->count(); ++row) {
        QListWidgetItem* item = m_ui->figuresList->item(row);
        const bool selected = m_selectedFigureIndex
                              && static_cast<std::size_t>(row) == *m_selectedFigureIndex;
        item->setForeground(QBrush(selected ? QColor(70, 89, 78) : QColor(47, 56, 51)));
    }

    if (!m_figures || count == 0) {
        m_ui->figureSelectionLabel->setText(QStringLiteral("Фигуры не созданы"));
    } else if (!m_selectedFigureIndex) {
        m_ui->figureSelectionLabel->setText(QStringLiteral("Нажмите на фигуру"));
    } else {
        const Figure& figure = container().at(*m_selectedFigureIndex);
        m_ui->figureSelectionLabel->setText(
            QStringLiteral("#%1  ·  %2")
                .arg(static_cast<qulonglong>(*m_selectedFigureIndex + 1))
                .arg(FigureFactory::typeName(figure.GetFigureType())));
    }

    const bool hasFigures = count > 0;
    m_ui->previousFigureButton->setEnabled(hasFigures);
    m_ui->nextFigureButton->setEnabled(hasFigures);
    m_ui->clearSelectionButton->setEnabled(m_selectedFigureIndex.has_value());
}

void MainWindow::selectFigure(std::size_t index)
{
    if (!m_figures || index >= container().size()) {
        clearFigureSelection();
        return;
    }

    m_selectedFigureIndex = index;
    {
        const QSignalBlocker sizeBlocker(m_ui->checkBoxAllSize);
        const QSignalBlocker rotateBlocker(m_ui->checkBoxAllRotate);
        m_ui->checkBoxAllSize->setChecked(false);
        m_ui->checkBoxAllRotate->setChecked(false);
    }
    updateFigureListSelection();
    resetFigurePens();
    Figure& figure = container().at(index);
    setFigureSelected(figure, true);
    showFigureInfo(figure);
    statusBar()->showMessage(
        QStringLiteral("Выбрано: фигура #%1").arg(static_cast<qulonglong>(index + 1)), 3000);
}

void MainWindow::clearFigureSelection()
{
    m_selectedFigureIndex.reset();
    if (m_ui) {
        {
            const QSignalBlocker sizeBlocker(m_ui->checkBoxAllSize);
            const QSignalBlocker rotateBlocker(m_ui->checkBoxAllRotate);
            m_ui->checkBoxAllSize->setChecked(false);
            m_ui->checkBoxAllRotate->setChecked(false);
        }
        clearCurrentFigureInfo();
        updateFigureListSelection();
    }
    resetFigurePens();
}

void MainWindow::onFigureListRowChanged(int row)
{
    if (!m_figures || !m_ui) {
        return;
    }
    if (row < 0) {
        clearFigureSelection();
        return;
    }

    const QListWidgetItem* item = m_ui->figuresList->item(row);
    if (!item) {
        return;
    }
    bool ok = false;
    const qulonglong index = item->data(Qt::UserRole).toULongLong(&ok);
    if (!ok || index >= container().size()) {
        clearFigureSelection();
        return;
    }
    selectFigure(static_cast<std::size_t>(index));
}

void MainWindow::onPreviousFigure()
{
    if (!m_figures || container().empty()) {
        return;
    }
    if (!m_selectedFigureIndex) {
        selectFigure(0);
        return;
    }
    const std::size_t current = *m_selectedFigureIndex;
    selectFigure(current == 0 ? 0 : current - 1);
}

void MainWindow::onNextFigure()
{
    if (!m_figures || container().empty()) {
        return;
    }
    if (!m_selectedFigureIndex) {
        selectFigure(0);
        return;
    }
    const std::size_t current = *m_selectedFigureIndex;
    selectFigure(std::min(current + 1, container().size() - 1));
}

void MainWindow::onClearFigureSelection()
{
    clearFigureSelection();
}

bool MainWindow::eventFilter(QObject* watched, QEvent* event)
{
    if (m_ui && m_ui->graphicsView && watched == m_ui->graphicsView->viewport()
        && event->type() == QEvent::MouseButtonPress && m_figures) {
        auto* mouseEvent = static_cast<QMouseEvent*>(event);
        if (mouseEvent->button() == Qt::LeftButton) {
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
            const QPointF scenePosition = m_ui->graphicsView->mapToScene(mouseEvent->position().toPoint());
#else
            const QPointF scenePosition = m_ui->graphicsView->mapToScene(mouseEvent->pos());
#endif
            const QList<QGraphicsItem*> items = m_scene.items(scenePosition);
            std::optional<std::size_t> selectedIndex;

            for (QGraphicsItem* item : items) {
                if (!item->isVisible()) {
                    continue;
                }
                bool ok = false;
                const quintptr figureId = item->data(Qt::UserRole).toULongLong(&ok);
                if (!ok) {
                    continue;
                }
                for (std::size_t index = 0; index < container().size(); ++index) {
                    if (reinterpret_cast<quintptr>(&container().at(index)) == figureId) {
                        selectedIndex = index;
                        break;
                    }
                }
                if (selectedIndex) {
                    break;
                }
            }

            if (selectedIndex) {
                selectFigure(*selectedIndex);
            } else {
                clearFigureSelection();
            }
            setFocus(Qt::OtherFocusReason);
            return true;
        }
    }

    return QMainWindow::eventFilter(watched, event);
}

void MainWindow::setLineEditSettings()
{
    const int intMin = std::numeric_limits<int>::min();
    const int intMax = std::numeric_limits<int>::max();

    setIntegerValidator(m_ui->lineEditCount, 1, kMaxFigureCount);
    setIntegerValidator(m_ui->lineEditX, intMin, intMax);
    setIntegerValidator(m_ui->lineEditY, intMin, intMax);
    setIntegerValidator(m_ui->lineEditW, 1, intMax);
    setIntegerValidator(m_ui->lineEditH, 1, intMax);
    setIntegerValidator(m_ui->lineEditNewW, 1, intMax);
    setIntegerValidator(m_ui->lineEditNewH, 1, intMax);
    setIntegerValidator(m_ui->lineEditDx, intMin, intMax);
    setIntegerValidator(m_ui->lineEditDy, intMin, intMax);

    const QList<QLineEdit*> currentFields = {
        m_ui->lineEditCurrentX,
        m_ui->lineEditCurrentY,
        m_ui->lineEditCurrentW,
        m_ui->lineEditCurrentH,
    };
    for (QLineEdit* edit : currentFields) {
        edit->setReadOnly(true);
        edit->setAlignment(Qt::AlignCenter);
    }
}

void MainWindow::clearInputFields()
{
    for (QLineEdit* edit : {m_ui->lineEditCount,
                            m_ui->lineEditX,
                            m_ui->lineEditY,
                            m_ui->lineEditW,
                            m_ui->lineEditH,
                            m_ui->lineEditNewW,
                            m_ui->lineEditNewH,
                            m_ui->lineEditDx,
                            m_ui->lineEditDy}) {
        edit->clear();
    }
    clearCurrentFigureInfo();
}

void MainWindow::clearCurrentFigureInfo()
{
    m_ui->lineEditCurrentX->clear();
    m_ui->lineEditCurrentY->clear();
    m_ui->lineEditCurrentW->clear();
    m_ui->lineEditCurrentH->clear();
}

void MainWindow::resetFigurePens()
{
    if (!m_figures) {
        return;
    }

    forEachMatchingFigure(container(), std::optional<FigureType>{}, [](std::size_t, Figure& figure) {
        setFigureSelected(figure, false);
    });
}

void MainWindow::showFigureInfo(const Figure& figure)
{
    m_ui->lineEditCurrentX->setText(QString::number(figure.GetX()));
    m_ui->lineEditCurrentY->setText(QString::number(figure.GetY()));
    m_ui->lineEditCurrentW->setText(QString::number(figure.GetW()));
    m_ui->lineEditCurrentH->setText(QString::number(figure.GetH()));
}

void MainWindow::onFigureTypeChanged(int index)
{
    if (!m_ui || index < 0) {
        return;
    }

    bool ok = false;
    const int typeValue = m_ui->figureTypeComboBox->itemData(index).toInt(&ok);
    if (!ok) {
        return;
    }

    const auto type = static_cast<FigureType>(typeValue);
    if (type == FigureType::AllFigures) {
        m_selectedFigureType.reset();
    } else if (type != FigureType::NotDefined) {
        m_selectedFigureType = type;
    } else {
        return;
    }

    const QString groupText = m_selectedFigureType
                                  ? QStringLiteral("Применить ко всем фигурам типа")
                                  : QStringLiteral("Применить ко всем фигурам");
    m_ui->checkBoxAllSize->setText(groupText);
    m_ui->checkBoxAllRotate->setText(groupText);
    clearInputFields();
    clearFigureSelection();
    syncFigureTypeTreeSelection(index);
}

void MainWindow::onRandomCreate()
{
    m_ui->lineEditCount->setText(QString::number(randomInt(kRandomCountMin, kRandomCountMax)));

    if (!m_selectedFigureType) {
        for (QLineEdit* edit : {m_ui->lineEditX, m_ui->lineEditY, m_ui->lineEditW, m_ui->lineEditH}) {
            edit->clear();
        }
        return;
    }

    const auto geometry = randomFigureGeometry(*m_selectedFigureType);
    m_ui->lineEditX->setText(QString::number(std::get<0>(geometry)));
    m_ui->lineEditY->setText(QString::number(std::get<1>(geometry)));
    m_ui->lineEditW->setText(QString::number(std::get<2>(geometry)));
    m_ui->lineEditH->setText(QString::number(std::get<3>(geometry)));
}

bool MainWindow::createAndAddFigure(FigureType type, int x, int y, int w, int h)
{
    try {
        const QList<QGraphicsItem*> previousItems = m_scene.items();
        auto figure = FigureFactory::create(type, &m_scene, x, y, w, h);
        if (!figureFits(figure->GetX(), figure->GetY(), figure->GetW(), figure->GetH())) {
            return false;
        }

        figure->Show();
        const quintptr figureId = reinterpret_cast<quintptr>(figure.get());
        for (QGraphicsItem* item : m_scene.items()) {
            if (!previousItems.contains(item)) {
                item->setData(Qt::UserRole, QVariant::fromValue<quintptr>(figureId));
            }
        }
        container().push_back(std::move(figure));
        refreshFigureList();
        return true;
    } catch (const std::exception& error) {
        QMessageBox::critical(this, QStringLiteral("Ошибка"), QString::fromUtf8(error.what()));
        return false;
    }
}

void MainWindow::createRandomFigures()
{
    bool ok = false;
    const int count = m_ui->lineEditCount->text().toInt(&ok);
    if (!ok || count <= 0 || count > kMaxFigureCount) {
        QMessageBox::warning(this,
                             QStringLiteral("Ошибка"),
                             QStringLiteral("Укажите количество фигур от 1 до %1.").arg(kMaxFigureCount));
        return;
    }

    const auto& types = FigureFactory::availableTypes();
    bool hasInvalidFigure = false;
    for (int i = 0; i < count; ++i) {
        const FigureType type = m_selectedFigureType.value_or(
            types.at(static_cast<std::size_t>(randomInt(0, static_cast<int>(types.size() - 1)))));
        const auto geometry = randomFigureGeometry(type);
        if (!createAndAddFigure(type,
                                std::get<0>(geometry),
                                std::get<1>(geometry),
                                std::get<2>(geometry),
                                std::get<3>(geometry))) {
            hasInvalidFigure = true;
        }
    }

    if (hasInvalidFigure) {
        QMessageBox::warning(this,
                             QStringLiteral("Ошибка"),
                             QStringLiteral("Некоторые фигуры не помещаются на холсте."));
    }
}

void MainWindow::onCreate()
{
    if (!m_figures) {
        return;
    }

    bool ok = false;
    const int count = m_ui->lineEditCount->text().toInt(&ok);
    if (!ok || count <= 0 || count > kMaxFigureCount) {
        QMessageBox::warning(this,
                             QStringLiteral("Ошибка"),
                             QStringLiteral("Укажите количество фигур от 1 до %1.").arg(kMaxFigureCount));
        return;
    }

    const QList<QLineEdit*> geometryFields = {
        m_ui->lineEditX, m_ui->lineEditY, m_ui->lineEditW, m_ui->lineEditH};
    const bool anyGeometryField = std::any_of(geometryFields.cbegin(), geometryFields.cend(), [](const QLineEdit* edit) {
        return !edit->text().isEmpty();
    });
    const bool allGeometryFields = std::all_of(geometryFields.cbegin(), geometryFields.cend(), [](const QLineEdit* edit) {
        return !edit->text().isEmpty();
    });

    if (anyGeometryField && !allGeometryFields) {
        QMessageBox::warning(this,
                             QStringLiteral("Ошибка"),
                             QStringLiteral("Заполните x, y, w и h или оставьте все поля пустыми."));
        return;
    }

    int x = 0;
    int y = 0;
    int w = 0;
    int h = 0;
    if (allGeometryFields
        && (!readInteger(m_ui->lineEditX, x)
            || !readInteger(m_ui->lineEditY, y)
            || !readInteger(m_ui->lineEditW, w)
            || !readInteger(m_ui->lineEditH, h)
            || !sizeIsValid(w, h))) {
        QMessageBox::warning(this,
                             QStringLiteral("Ошибка"),
                             QStringLiteral("Проверьте координаты и размеры фигуры."));
        return;
    }

    if (!m_selectedFigureType) {
        createRandomFigures();
        clearInputFields();
        clearFigureSelection();
        refreshFigureList();
        return;
    }

    bool hasInvalidFigure = false;
    for (int i = 0; i < count; ++i) {
        if (allGeometryFields) {
            hasInvalidFigure = !createAndAddFigure(*m_selectedFigureType, x, y, w, h) || hasInvalidFigure;
        } else {
            const auto geometry = randomFigureGeometry(*m_selectedFigureType);
            hasInvalidFigure = !createAndAddFigure(*m_selectedFigureType,
                                                   std::get<0>(geometry),
                                                   std::get<1>(geometry),
                                                   std::get<2>(geometry),
                                                   std::get<3>(geometry))
                               || hasInvalidFigure;
        }
    }

    if (hasInvalidFigure) {
        QMessageBox::warning(this,
                             QStringLiteral("Ошибка"),
                             QStringLiteral("Некоторые фигуры не помещаются на холсте."));
    }
    clearInputFields();
    clearFigureSelection();
    refreshFigureList();
}

void MainWindow::onDeleteFigures()
{
    if (!m_figures || container().empty()) {
        QMessageBox::critical(this,
                              QStringLiteral("Ошибка"),
                              QStringLiteral("Массив фигур пуст. Добавьте фигуры для удаления."));
        return;
    }

    auto& figures = container();
    if (m_selectedFigureIndex && *m_selectedFigureIndex < figures.size()) {
        const std::size_t index = *m_selectedFigureIndex;
        figures.Iterate(ActionType::ERASE, index);
        m_selectedFigureIndex.reset();
        refreshFigureList();
        if (figures.empty()) {
            clearFigureSelection();
        } else {
            selectFigure(std::min(index, figures.size() - 1));
        }
        return;
    }

    const std::size_t oldSize = figures.size();
    for (std::size_t i = 0; i < figures.size();) {
        if (matchesType(figures.at(i), m_selectedFigureType)) {
            figures.Iterate(ActionType::ERASE, i);
        } else {
            ++i;
        }
    }
    refreshFigureList();
    clearFigureSelection();

    if (oldSize == figures.size()) {
        QMessageBox::information(this,
                                 QStringLiteral("Информация"),
                                 QStringLiteral("Фигуры выбранного типа отсутствуют."));
    }
}

void MainWindow::onToggleVisibility()
{
    if (!m_figures || container().empty()) {
        QMessageBox::critical(this,
                              QStringLiteral("Ошибка"),
                              QStringLiteral("Массив фигур пуст. Добавьте фигуры для обработки."));
        return;
    }

    if (m_selectedFigureIndex && *m_selectedFigureIndex < container().size()) {
        const std::size_t index = *m_selectedFigureIndex;
        container().Iterate(ActionType::TOGGLE_VISIBLE, index);
        refreshFigureList();
        selectFigure(index);
        return;
    }

    forEachMatchingFigure(container(), m_selectedFigureType, [this](std::size_t index, Figure&) {
        container().Iterate(ActionType::TOGGLE_VISIBLE, index);
    });
    refreshFigureList();
}

void MainWindow::onRandomSize()
{
    const auto& types = FigureFactory::availableTypes();
    const FigureType type = m_selectedFigureType.value_or(
        types.at(static_cast<std::size_t>(randomInt(0, static_cast<int>(types.size() - 1)))));
    const auto geometry = randomFigureGeometry(type);

    m_ui->lineEditNewW->setText(QString::number(std::get<2>(geometry)));
    m_ui->lineEditNewH->setText(QString::number(std::get<3>(geometry)));
    m_ui->lineEditDx->setText(QString::number(randomInt(-kRandomOffset, kRandomOffset)));
    m_ui->lineEditDy->setText(QString::number(randomInt(-kRandomOffset, kRandomOffset)));
}

void MainWindow::onApplySize()
{
    if (!m_figures || container().empty()) {
        QMessageBox::critical(this,
                              QStringLiteral("Ошибка"),
                              QStringLiteral("Массив фигур пуст. Добавьте фигуры для изменения."));
        return;
    }

    const bool newWEmpty = m_ui->lineEditNewW->text().isEmpty();
    const bool newHEmpty = m_ui->lineEditNewH->text().isEmpty();
    const bool dxEmpty = m_ui->lineEditDx->text().isEmpty();
    const bool dyEmpty = m_ui->lineEditDy->text().isEmpty();

    if (newWEmpty != newHEmpty || dxEmpty != dyEmpty) {
        QMessageBox::warning(this,
                             QStringLiteral("Ошибка"),
                             QStringLiteral("Заполняйте размеры и смещение парами полей."));
        return;
    }
    if (newWEmpty && dxEmpty) {
        QMessageBox::warning(this,
                             QStringLiteral("Ошибка"),
                             QStringLiteral("Укажите новые размеры или смещение."));
        return;
    }

    int newW = 0;
    int newH = 0;
    int dx = 0;
    int dy = 0;
    if (!newWEmpty
        && (!readInteger(m_ui->lineEditNewW, newW)
            || !readInteger(m_ui->lineEditNewH, newH)
            || !sizeIsValid(newW, newH))) {
        QMessageBox::warning(this,
                             QStringLiteral("Ошибка"),
                             QStringLiteral("Некорректные размеры фигуры."));
        return;
    }
    if (!dxEmpty && (!readInteger(m_ui->lineEditDx, dx) || !readInteger(m_ui->lineEditDy, dy))) {
        QMessageBox::warning(this, QStringLiteral("Ошибка"), QStringLiteral("Некорректное смещение."));
        return;
    }

    const bool groupOperation = m_ui->checkBoxAllSize->isChecked();
    std::vector<std::size_t> targets;
    if (groupOperation) {
        forEachMatchingFigure(container(), m_selectedFigureType, [&](std::size_t index, Figure&) {
            targets.push_back(index);
        });
    } else {
        if (!m_selectedFigureIndex || *m_selectedFigureIndex >= container().size()) {
            QMessageBox::warning(this,
                                 QStringLiteral("Фигура не выбрана"),
                                 QStringLiteral("Нажмите на фигуру на холсте или в навигаторе."));
            return;
        }
        targets.push_back(*m_selectedFigureIndex);
    }

    if (targets.empty()) {
        QMessageBox::warning(this,
                             QStringLiteral("Ошибка"),
                             QStringLiteral("Фигуры выбранного типа отсутствуют."));
        return;
    }

    resetFigurePens();
    auto& figures = container();
    bool hasInvalidFigure = false;
    for (std::size_t index : targets) {
        Figure& figure = figures.at(index);
        int targetW = newWEmpty ? figure.GetW() : newW;
        int targetH = newHEmpty ? figure.GetH() : newH;
        if (!newWEmpty && requiresEqualSides(figure.GetFigureType())) {
            targetH = targetW;
        }

        if (!moveIsValid(figure.GetX(), figure.GetY(), targetW, targetH, dx, dy)) {
            hasInvalidFigure = true;
            continue;
        }

        if (!dxEmpty) {
            figures.Iterate(ActionType::MOVE, index, dx, dy);
        }
        if (!newWEmpty) {
            figure.SetSize(targetW, targetH);
            figure.Show();
        }
        setFigureSelected(figure, true);
        if (!groupOperation) {
            showFigureInfo(figure);
        }
    }

    if (groupOperation) {
        m_selectedFigureIndex.reset();
    }
    refreshFigureList();

    if (hasInvalidFigure) {
        QMessageBox::warning(this,
                             QStringLiteral("Ошибка"),
                             QStringLiteral("Некоторые фигуры не помещаются на холсте."));
    }
}

void MainWindow::onAllSizeChanged(int state)
{
    if (!m_figures) {
        return;
    }

    const bool selectAll = state == Qt::Checked;
    if (!selectAll) {
        resetFigurePens();
        return;
    }

    {
        const QSignalBlocker rotateBlocker(m_ui->checkBoxAllRotate);
        m_ui->checkBoxAllRotate->setChecked(false);
    }
    m_selectedFigureIndex.reset();
    updateFigureListSelection();
    clearCurrentFigureInfo();
    resetFigurePens();

    bool found = false;
    forEachMatchingFigure(container(), m_selectedFigureType, [&](std::size_t, Figure& figure) {
        setFigureSelected(figure, true);
        found = true;
    });

    if (!found) {
        QMessageBox::warning(this,
                             QStringLiteral("Фигуры не выделены"),
                             QStringLiteral("Фигуры выбранного типа отсутствуют на холсте."));
        const QSignalBlocker blocker(m_ui->checkBoxAllSize);
        m_ui->checkBoxAllSize->setChecked(false);
    }
}

void MainWindow::onAllRotateChanged(int state)
{
    if (!m_figures) {
        return;
    }

    const bool selectAll = state == Qt::Checked;
    if (!selectAll) {
        resetFigurePens();
        return;
    }

    {
        const QSignalBlocker sizeBlocker(m_ui->checkBoxAllSize);
        m_ui->checkBoxAllSize->setChecked(false);
    }
    m_selectedFigureIndex.reset();
    updateFigureListSelection();
    clearCurrentFigureInfo();
    resetFigurePens();

    bool found = false;
    forEachMatchingFigure(container(), m_selectedFigureType, [&](std::size_t, Figure& figure) {
        setFigureSelected(figure, true);
        found = true;
    });

    if (!found) {
        QMessageBox::warning(this,
                             QStringLiteral("Фигуры не выделены"),
                             QStringLiteral("Фигуры выбранного типа отсутствуют на холсте."));
        const QSignalBlocker blocker(m_ui->checkBoxAllRotate);
        m_ui->checkBoxAllRotate->setChecked(false);
    }
}

void MainWindow::rotateSelectedFigures(int degrees)
{
    if (!m_figures || container().empty()) {
        QMessageBox::critical(this,
                              QStringLiteral("Ошибка"),
                              QStringLiteral("Массив фигур пуст. Добавьте фигуры для поворота."));
        return;
    }

    if (m_ui->checkBoxAllRotate->isChecked()) {
        bool found = false;
        forEachMatchingFigure(container(), m_selectedFigureType, [&](std::size_t, Figure& figure) {
            figure.Rotate(degrees);
            figure.Show();
            found = true;
        });
        m_selectedFigureIndex.reset();
        refreshFigureList();
        if (!found) {
            QMessageBox::warning(this,
                                 QStringLiteral("Ошибка"),
                                 QStringLiteral("Фигуры выбранного типа отсутствуют."));
        }
        return;
    }

    if (!m_selectedFigureIndex || *m_selectedFigureIndex >= container().size()) {
        QMessageBox::warning(this,
                             QStringLiteral("Фигура не выбрана"),
                             QStringLiteral("Нажмите на фигуру на холсте или в навигаторе."));
        return;
    }

    Figure& figure = container().at(*m_selectedFigureIndex);
    figure.Rotate(degrees);
    figure.Show();
    setFigureSelected(figure, true);
    refreshFigureList();
    showFigureInfo(figure);
}

void MainWindow::onRotateLeft()
{
    rotateSelectedFigures(-kRotationStep);
}

void MainWindow::onRotateRight()
{
    rotateSelectedFigures(kRotationStep);
}

bool MainWindow::figureFits(int x, int y, int w, int h) const
{
    const QRectF bounds = QRectF(x, y, w, h).normalized();
    return m_scene.sceneRect().contains(bounds);
}

bool MainWindow::sizeIsValid(int w, int h) const
{
    return w > 0 && h > 0 && w <= m_scene.sceneRect().width() && h <= m_scene.sceneRect().height();
}

bool MainWindow::moveIsValid(int x, int y, int w, int h, int dx, int dy) const
{
    const QRectF moved = QRectF(x, y, w, h).translated(dx, dy).normalized();
    return m_scene.sceneRect().contains(moved);
}

std::tuple<int, int, int, int> MainWindow::randomFigureGeometry(FigureType type) const
{
    if (type == FigureType::NotDefined || type == FigureType::AllFigures) {
        const auto& types = FigureFactory::availableTypes();
        type = types.at(static_cast<std::size_t>(randomInt(0, static_cast<int>(types.size() - 1))));
    }

    const int maxWidth = static_cast<int>(m_scene.sceneRect().width());
    const int maxHeight = static_cast<int>(m_scene.sceneRect().height());
    int w = kMinFigureSize;
    int h = kMinFigureSize;

    if (requiresEqualSides(type)) {
        const int maxSide = std::max(kMinFigureSize, std::min(maxWidth, maxHeight) / 2);
        w = h = randomInt(kMinFigureSize, maxSide);
    } else if (type == FigureType::House) {
        const int maxBase = std::max(kMinFigureSize, std::min(maxWidth, (maxHeight * 2) / 3));
        w = randomInt(kMinFigureSize, maxBase);
        h = w + w / 2;
    } else {
        w = randomInt(kMinFigureSize, std::max(kMinFigureSize, maxWidth / 3));
        h = randomInt(kMinFigureSize, std::max(kMinFigureSize, maxHeight / 3));
    }

    w = std::min(w, maxWidth);
    h = std::min(h, maxHeight);
    const int maxX = std::max(0, maxWidth - w);
    const int maxY = std::max(0, maxHeight - h);
    return {randomInt(0, maxX), randomInt(0, maxY), w, h};
}

void MainWindow::keyPressEvent(QKeyEvent* event)
{
    int dx = 0;
    int dy = 0;
    switch (event->key()) {
    case Qt::Key_Left:
    case Qt::Key_A:
        dx = -kMoveStep;
        break;
    case Qt::Key_Right:
    case Qt::Key_D:
        dx = kMoveStep;
        break;
    case Qt::Key_Up:
    case Qt::Key_W:
        dy = -kMoveStep;
        break;
    case Qt::Key_Down:
    case Qt::Key_S:
        dy = kMoveStep;
        break;
    default:
        QMainWindow::keyPressEvent(event);
        return;
    }

    if (!m_figures) {
        QMainWindow::keyPressEvent(event);
        return;
    }

    auto& figures = container();
    if (m_selectedFigureIndex && *m_selectedFigureIndex < figures.size()) {
        const std::size_t index = *m_selectedFigureIndex;
        Figure& figure = figures.at(index);
        if (moveIsValid(figure.GetX(), figure.GetY(), figure.GetW(), figure.GetH(), dx, dy)) {
            figures.Iterate(ActionType::MOVE, index, dx, dy);
            refreshFigureList();
            showFigureInfo(figure);
        }
    } else {
        forEachMatchingFigure(figures, m_selectedFigureType, [this, dx, dy](std::size_t index, Figure& figure) {
            if (moveIsValid(figure.GetX(), figure.GetY(), figure.GetW(), figure.GetH(), dx, dy)) {
                container().Iterate(ActionType::MOVE, index, dx, dy);
            }
        });
        refreshFigureList();
    }
    event->accept();
}

void MainWindow::scheduleCanvasFit()
{
    if (m_canvasFitPending || !m_ui || !m_ui->graphicsView) {
        return;
    }

    m_canvasFitPending = true;
    QTimer::singleShot(0, this, [this] {
        if (m_ui && m_ui->graphicsView && m_ui->graphicsView->scene()) {
            m_ui->graphicsView->resetTransform();
            m_ui->graphicsView->fitInView(m_scene.sceneRect(), Qt::KeepAspectRatio);
        }
        m_canvasFitPending = false;
    });
}

void MainWindow::resizeEvent(QResizeEvent* event)
{
    QMainWindow::resizeEvent(event);
    scheduleCanvasFit();
}
