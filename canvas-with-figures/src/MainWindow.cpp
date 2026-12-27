#include "MainWindow.h"
#include "ui_MainWindow.h"

#include "figures/FigureFactory.h"
#include "figures/FigureStyle.h"

#include <QAbstractItemView>
#include <QCheckBox>
#include <QComboBox>
#include <QIntValidator>
#include <QItemSelectionModel>
#include <QLineEdit>
#include <QList>
#include <QMessageBox>
#include <QPainter>
#include <QPushButton>
#include <QResizeEvent>
#include <QSignalBlocker>
#include <QSize>
#include <QStandardItem>
#include <QStandardItemModel>
#include <QStatusBar>
#include <QTreeView>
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

    resize(kWindowWidth, kWindowHeight);
    setMinimumSize(kMinimumWindowWidth, kMinimumWindowHeight);

    m_ui->graphicsView->setScene(&m_scene);
    m_ui->graphicsView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_ui->graphicsView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_ui->graphicsView->setBackgroundBrush(Qt::white);
    m_ui->graphicsView->setRenderHint(QPainter::Antialiasing);
    m_ui->graphicsView->setAlignment(Qt::AlignLeft | Qt::AlignTop);

    const QList<QPushButton*> iconButtons = {
        m_ui->randomCreateButton,
        m_ui->createButton,
        m_ui->deleteButton,
        m_ui->visibilityButton,
        m_ui->searchSizeButton,
        m_ui->randomSizeButton,
        m_ui->applySizeButton,
        m_ui->searchRotateButton,
        m_ui->rotateLeftButton,
        m_ui->rotateRightButton,
    };
    for (QPushButton* button : iconButtons) {
        button->setIconSize(QSize(18, 18));
    }

    initializeContainer();
    fillFigureTree();
    connectUi();
    setLineEditSettings();
    onFigureTypeChanged(m_ui->treeViewFigures->currentIndex());

    statusBar()->showMessage(
        QStringLiteral("Холст: %1 × %2").arg(kCanvasWidth).arg(kCanvasHeight));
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

void MainWindow::fillFigureTree()
{
    // The view does not own its model, so give the model the view as its Qt parent.
    auto* model = new QStandardItemModel(m_ui->treeViewFigures);
    m_ui->treeViewFigures->setModel(model);
    m_ui->treeViewFigures->setHeaderHidden(true);
    m_ui->treeViewFigures->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_ui->treeViewFigures->setSelectionMode(QAbstractItemView::SingleSelection);

    const auto makeItem = [](FigureType type) {
        auto* item = new QStandardItem(FigureFactory::typeName(type));
        item->setData(static_cast<int>(type), Qt::UserRole);
        item->setEditable(false);
        return item;
    };

    // The root represents "All figures" and contains the concrete figure types.
    auto* allFiguresItem = makeItem(FigureType::AllFigures);
    model->appendRow(allFiguresItem);
    for (FigureType type : FigureFactory::availableTypes()) {
        allFiguresItem->appendRow(makeItem(type));
    }

    m_ui->treeViewFigures->expandAll();
    m_ui->treeViewFigures->setCurrentIndex(allFiguresItem->index());
}

void MainWindow::connectUi()
{
    connect(m_ui->treeViewFigures->selectionModel(),
            &QItemSelectionModel::currentChanged,
            this,
            [this](const QModelIndex& current, const QModelIndex&) {
                onFigureTypeChanged(current);
            });
    connect(m_ui->containerComboBox,
            &QComboBox::currentIndexChanged,
            this,
            &MainWindow::onContainerTypeChanged);
    connect(m_ui->randomCreateButton, &QPushButton::clicked, this, &MainWindow::onRandomCreate);
    connect(m_ui->createButton, &QPushButton::clicked, this, &MainWindow::onCreate);
    connect(m_ui->deleteButton, &QPushButton::clicked, this, &MainWindow::onDeleteFigures);
    connect(m_ui->visibilityButton, &QPushButton::clicked, this, &MainWindow::onToggleVisibility);
    connect(m_ui->searchSizeButton, &QPushButton::clicked, this, &MainWindow::onSearchFigureSize);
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
    connect(m_ui->searchRotateButton,
            &QPushButton::clicked,
            this,
            &MainWindow::onSearchFigureForRotate);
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
    updateFigureCount();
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
    updateFigureCount();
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

void MainWindow::setLineEditSettings()
{
    const int intMin = std::numeric_limits<int>::min();
    const int intMax = std::numeric_limits<int>::max();

    setIntegerValidator(m_ui->lineEditCount, 1, kMaxFigureCount);
    setIntegerValidator(m_ui->lineEditX, intMin, intMax);
    setIntegerValidator(m_ui->lineEditY, intMin, intMax);
    setIntegerValidator(m_ui->lineEditW, 1, intMax);
    setIntegerValidator(m_ui->lineEditH, 1, intMax);
    setIntegerValidator(m_ui->lineEditIndexSize, 1, intMax);
    setIntegerValidator(m_ui->lineEditNewW, 1, intMax);
    setIntegerValidator(m_ui->lineEditNewH, 1, intMax);
    setIntegerValidator(m_ui->lineEditDx, intMin, intMax);
    setIntegerValidator(m_ui->lineEditDy, intMin, intMax);
    setIntegerValidator(m_ui->lineEditRotate, 1, intMax);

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
                            m_ui->lineEditIndexSize,
                            m_ui->lineEditNewW,
                            m_ui->lineEditNewH,
                            m_ui->lineEditDx,
                            m_ui->lineEditDy,
                            m_ui->lineEditRotate}) {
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

void MainWindow::onFigureTypeChanged(const QModelIndex& index)
{
    if (!index.isValid()) {
        return;
    }

    const QVariant typeData = index.data(Qt::UserRole);
    if (!typeData.isValid()) {
        return;
    }

    bool ok = false;
    const int typeValue = typeData.toInt(&ok);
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

    m_ui->selectedTypeLabel->setText(FigureFactory::typeName(type));

    const QSignalBlocker sizeBlocker(m_ui->checkBoxAllSize);
    const QSignalBlocker rotateBlocker(m_ui->checkBoxAllRotate);
    m_ui->checkBoxAllSize->setChecked(false);
    m_ui->checkBoxAllRotate->setChecked(false);
    m_ui->lineEditIndexSize->setReadOnly(false);
    m_ui->lineEditRotate->setReadOnly(false);

    clearInputFields();
    resetFigurePens();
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
        auto figure = FigureFactory::create(type, &m_scene, x, y, w, h);
        if (!figureFits(figure->GetX(), figure->GetY(), figure->GetW(), figure->GetH())) {
            return false;
        }

        figure->Show();
        container().push_back(std::move(figure));
        updateFigureCount();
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
    const std::size_t oldSize = figures.size();
    for (std::size_t i = 0; i < figures.size();) {
        if (matchesType(figures.at(i), m_selectedFigureType)) {
            figures.Iterate(ActionType::ERASE, i);
        } else {
            ++i;
        }
    }
    updateFigureCount();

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

    forEachMatchingFigure(container(), m_selectedFigureType, [this](std::size_t index, Figure&) {
        container().Iterate(ActionType::TOGGLE_VISIBLE, index);
    });
}

void MainWindow::onSearchFigureSize()
{
    if (!m_figures || container().empty()) {
        QMessageBox::critical(this,
                              QStringLiteral("Ошибка"),
                              QStringLiteral("Массив фигур пуст. Добавьте фигуры для поиска."));
        return;
    }

    resetFigurePens();
    int index = 0;
    if (!readInteger(m_ui->lineEditIndexSize, index) || index <= 0) {
        QMessageBox::warning(this, QStringLiteral("Ошибка"), QStringLiteral("Введите корректный индекс."));
        return;
    }

    const auto found = findFigureIndex(index);
    if (!found) {
        QMessageBox::warning(this,
                             QStringLiteral("Ошибка"),
                             QStringLiteral("Фигура с данным индексом не найдена."));
        return;
    }

    Figure& figure = container().at(*found);
    setFigureSelected(figure, true);
    showFigureInfo(figure);
}

std::optional<std::size_t> MainWindow::findFigureIndex(int oneBasedIndex)
{
    if (oneBasedIndex <= 0) {
        return std::nullopt;
    }

    const std::size_t requested = static_cast<std::size_t>(oneBasedIndex - 1);
    std::size_t current = 0;
    std::optional<std::size_t> result;
    forEachMatchingFigure(container(), m_selectedFigureType, [&](std::size_t index, Figure&) {
        if (!result && current == requested) {
            result = index;
        }
        ++current;
    });
    return result;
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

    std::vector<std::size_t> targets;
    if (m_ui->checkBoxAllSize->isChecked()) {
        forEachMatchingFigure(container(), m_selectedFigureType, [&](std::size_t index, Figure&) {
            targets.push_back(index);
        });
    } else {
        int index = 0;
        if (!readInteger(m_ui->lineEditIndexSize, index) || index <= 0) {
            QMessageBox::warning(this,
                                 QStringLiteral("Ошибка"),
                                 QStringLiteral("Введите корректный индекс или выберите «Все»."));
            return;
        }
        const auto found = findFigureIndex(index);
        if (!found) {
            QMessageBox::warning(this,
                                 QStringLiteral("Ошибка"),
                                 QStringLiteral("Фигура с данным индексом не найдена."));
            return;
        }
        targets.push_back(*found);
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
        showFigureInfo(figure);
    }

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
    m_ui->lineEditIndexSize->setReadOnly(selectAll);

    if (!selectAll) {
        resetFigurePens();
        clearCurrentFigureInfo();
        return;
    }

    m_ui->lineEditIndexSize->clear();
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
        m_ui->lineEditIndexSize->setReadOnly(false);
    }
}

void MainWindow::onSearchFigureForRotate()
{
    if (!m_figures || container().empty()) {
        QMessageBox::critical(this,
                              QStringLiteral("Ошибка"),
                              QStringLiteral("Массив фигур пуст. Добавьте фигуры для поиска."));
        return;
    }

    resetFigurePens();
    int index = 0;
    if (!readInteger(m_ui->lineEditRotate, index) || index <= 0) {
        QMessageBox::warning(this, QStringLiteral("Ошибка"), QStringLiteral("Введите корректный индекс."));
        return;
    }

    const auto found = findFigureIndex(index);
    if (!found) {
        QMessageBox::warning(this,
                             QStringLiteral("Ошибка"),
                             QStringLiteral("Фигура с данным индексом не найдена."));
        return;
    }

    Figure& figure = container().at(*found);
    setFigureSelected(figure, true);
    showFigureInfo(figure);
}

void MainWindow::onAllRotateChanged(int state)
{
    if (!m_figures) {
        return;
    }

    const bool selectAll = state == Qt::Checked;
    m_ui->lineEditRotate->setReadOnly(selectAll);

    if (!selectAll) {
        resetFigurePens();
        return;
    }

    m_ui->lineEditRotate->clear();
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
        m_ui->lineEditRotate->setReadOnly(false);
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
        forEachMatchingFigure(container(), m_selectedFigureType, [&](std::size_t, Figure& figure) {
            figure.Rotate(degrees);
            figure.Show();
        });
        return;
    }

    int index = 0;
    if (!readInteger(m_ui->lineEditRotate, index) || index <= 0) {
        QMessageBox::warning(this,
                             QStringLiteral("Ошибка"),
                             QStringLiteral("Введите корректный индекс или выберите «Все»."));
        return;
    }

    const auto found = findFigureIndex(index);
    if (!found) {
        QMessageBox::warning(this,
                             QStringLiteral("Ошибка"),
                             QStringLiteral("Фигура с данным индексом не найдена."));
        return;
    }

    Figure& figure = container().at(*found);
    figure.Rotate(degrees);
    figure.Show();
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
    for (std::size_t i = 0; i < figures.size(); ++i) {
        Figure& figure = figures.at(i);
        if (matchesType(figure, m_selectedFigureType)
            && moveIsValid(figure.GetX(), figure.GetY(), figure.GetW(), figure.GetH(), dx, dy)) {
            figures.Iterate(ActionType::MOVE, i, dx, dy);
        }
    }
    event->accept();
}

void MainWindow::resizeEvent(QResizeEvent* event)
{
    QMainWindow::resizeEvent(event);
    if (m_ui && m_ui->graphicsView && m_ui->graphicsView->scene()) {
        m_ui->graphicsView->fitInView(m_scene.sceneRect(), Qt::KeepAspectRatio);
    }
}
