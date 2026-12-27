#include "MainWindow.h"
#include "ui_MainWindow.h"

#include "figures/Circle.h"
#include "figures/Ellipse.h"
#include "figures/House.h"
#include "figures/Line.h"
#include "figures/Rectangle.h"
#include "figures/Rhomb.h"
#include "figures/Ring.h"
#include "figures/Square.h"
#include "figures/Trapezoid.h"

#include <random>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_ui(new Ui::MainWindow)
    , m_scene(nullptr)
{
    m_ui->setupUi(this);
    this->setFixedSize(1300, 760);

    // Создаем сцену с фиксированными размерами
    m_scene = std::make_unique<QGraphicsScene>(0, 0, 1260, 557, this);
    m_ui->graphicsView->setScene(m_scene.get());

    // Отключаем прокрутку холста.
    // То есть, мы не можем прокручивать его как интернет карту. Потому что иначе бы
    // это привело к бесконенчому холсту. А так у него есть рамки благодаря отключению прокрутки.
    m_ui->graphicsView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_ui->graphicsView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    // Устанавливаем размер QGraphicsView, то есть,
    // задаём размеры нашему холсту
    m_ui->graphicsView->setFixedSize(1260, 557);

    chooseContainerType();
    fillComboBox();
    setLineEditSettings();
}

MainWindow::~MainWindow()
{
    delete m_ui;
}

void MainWindow::keyPressEvent(QKeyEvent *event) {
    std::visit(
        [this, event](auto& container) {
            if (container.empty()) {
                QMainWindow::keyPressEvent(nullptr);
                return;
            }

            int dx = 0;
            int dy = 0;

            // Определяем направление перемещения
            switch (event->key()) {
            case Qt::Key_Left:
            case Qt::Key_A:
                dx = -10; // Перемещение влево на 10 пикселей
                break;
            case Qt::Key_Right:
            case Qt::Key_D:
                dx = 10; // Перемещение вправо на 10 пикселей
                break;
            case Qt::Key_Up:
            case Qt::Key_W:
                dy = -10; // Перемещение вверх на 10 пикселей
                break;
            case Qt::Key_Down:
            case Qt::Key_S:
                dy = 10; // Перемещение вниз на 10 пикселей
                break;
            default:
                return;
            }

            for (size_t i = 0; i < container.size(); ++i) {
                if (moveIsCorrect(container.at(i).GetX(),
                                  container.at(i).GetY(),
                                  container.at(i).GetW(),
                                  container.at(i).GetH(),
                                  dx,
                                  dy)) {
                    container.Iterate(ActionType::MOVE, i, dx, dy);
                }
            }
        },
        m_figures.value());
}

// Заполняем выпадающий список доступными фигурами для выбора
void MainWindow::fillComboBox()
{
    m_ui->comboBox->addItem("Все типы");
    m_ui->comboBox->setCurrentText("Все типы");
    m_ui->comboBox->addItem("Эллипс");
    m_ui->comboBox->addItem("Окружность");
    m_ui->comboBox->addItem("Прямоугольник");
    m_ui->comboBox->addItem("Квадрат");
    m_ui->comboBox->addItem("Линия");
    m_ui->comboBox->addItem("Кольцо");
    m_ui->comboBox->addItem("Дом");
    m_ui->comboBox->addItem("Трапеция");
    m_ui->comboBox->addItem("Ромб");
    m_ui->comboBox->addItem("Четырехугольник");
}

void MainWindow::setLineEditSettings()
{
    QList<QLineEdit*> lineEdits = findChildren<QLineEdit*>();

    for (QLineEdit* lineEdit : lineEdits) {
        if (lineEdit->parentWidget() == m_ui->page) {
            lineEdit->setMaxLength(5);
            lineEdit->setAlignment(Qt::AlignCenter);
        }
    }
    // Сообщаем, что эти лейблы lineEdit доступны только для чтения,
    // туда будет выводиться информация о текущих значениях X, Y, Width и Height
    m_ui->lineEdit_current_x->setReadOnly(true);
    m_ui->lineEdit_current_y->setReadOnly(true);
    m_ui->lineEdit_current_w->setReadOnly(true);
    m_ui->lineEdit_current_h->setReadOnly(true);
}

void MainWindow::clearLineEdit()
{
    // Проходимся по всем лейблам, в которые можно вводить текст (они имеют тип QLineEdit*),
    // и чистим их от содержимого
    QList<QLineEdit*> lineEdits = findChildren<QLineEdit*>();
    for (QLineEdit* lineEdit : lineEdits) {
        if (lineEdit->parentWidget() == m_ui->page) {
            lineEdit->clear();
        }
    }
}

void MainWindow::chooseContainerType()
{
    QStringList options = {"DynamicArray", "DynamicList"};
    bool ok;
    QString choice = QInputDialog::getItem(this, "Выбор контейнера", "Выберите контейнер:", options, 0, false, &ok);

    if (ok) {
        if (choice == "DynamicArray") {
            m_figures.emplace(std::in_place_type_t<DynamicArray>{});
        } else if (choice == "DynamicList") {
            m_figures.emplace(std::in_place_type_t<DynamicList>{});
        }
    } else {
        QMessageBox::warning(this, "Ошибка", "Контейнер не выбран. Приложение будет закрыто.");
        exit(0);
    }
}

void MainWindow::createRandomFigures()
{
    size_t count = static_cast<size_t>(m_ui->lineEdit_count->text().toInt());

    if (count == 0) {
        QMessageBox::warning(this, "Ошибка", "Укажите количество фигур.");
        return;
    }

    std::vector<FigureType> all_figure_types = {FigureType::Ellipse,
                                                FigureType::Circle,
                                                FigureType::Rectangle,
                                                FigureType::Square,
                                                FigureType::Ring,
                                                FigureType::House,
                                                FigureType::Trapezoid,
                                                FigureType::Rhomb};

    for (size_t i = 0; i < count; ++i) {
        size_t index = GetRandomNumber(0, all_figure_types.size() - 1);

        switch (index) {
        case 0:
            m_currentFigure = std::make_unique<Ellipse>();
            m_currentFigure.get()->SetFigureType(FigureType::Ellipse);
            break;
        case 1:
            m_currentFigure = std::make_unique<Circle>();
            m_currentFigure.get()->SetFigureType(FigureType::Circle);
            break;
        case 2:
            m_currentFigure = std::make_unique<Rectangle>();
            m_currentFigure.get()->SetFigureType(FigureType::Rectangle);
            break;
        case 3:
            m_currentFigure = std::make_unique<Square>();
            m_currentFigure.get()->SetFigureType(FigureType::Square);
            break;
        case 4:
            m_currentFigure = std::make_unique<Ring>();
            m_currentFigure.get()->SetFigureType(FigureType::Ring);
            break;
        case 5:
            m_currentFigure = std::make_unique<House>();
            m_currentFigure.get()->SetFigureType(FigureType::House);
            break;
        case 6:
            m_currentFigure = std::make_unique<Trapezoid>();
            m_currentFigure.get()->SetFigureType(FigureType::Trapezoid);
            break;
        case 7:
            m_currentFigure = std::make_unique<Rhomb>();
            m_currentFigure.get()->SetFigureType(FigureType::Rhomb);
            break;
        }

        // Случайный выбор типа фигуры
        FigureType randomType = all_figure_types[index];

        // Генерация случайных координат и размеров
        auto [x, y, w, h] = getCorrectFigure();

        try {
            if (!coordsIsCorrect(x, y) || !sizeIsCorrect(w, h)) {
                QMessageBox::warning(this, "Ошибка", "Фигура выходит за пределы холста.");
                continue;
            }

            auto figure = createFigure(randomType, x, y, w, h);
            figure->Show();
            std::visit([&](auto &container) { container.pusm_hback(std::move(figure)); },
                       m_figures.value());
        } catch (const std::exception& e) {
            QMessageBox::critical(this, "Ошибка", e.what());
        }
    }
    m_currentFigure = nullptr;
}

std::unique_ptr<Figure> MainWindow::createFigure(FigureType type, int x, int y, int w, int h)
{
    switch (type) {
    case FigureType::Ellipse:
        return std::make_unique<Ellipse>(m_scene.get(), x, y, w / 2, h / 2);
    case FigureType::Circle:
        return std::make_unique<Circle>(m_scene.get(), x, y, w / 2, w / 2);
    case FigureType::Rectangle:
        return std::make_unique<Rectangle>(m_scene.get(), x, y, w, h);
    case FigureType::Square:
        return std::make_unique<Square>(m_scene.get(), x, y, std::min(w, h));
    case FigureType::Line:
        return std::make_unique<Line>(m_scene.get(), x, y, w, h);
    case FigureType::Ring:
        return std::make_unique<Ring>(m_scene.get(), x, y, w / 2, w / 4);
    case FigureType::House:
        return std::make_unique<House>(m_scene.get(), x, y, std::min(w, h));
    case FigureType::Trapezoid:
        return std::make_unique<Trapezoid>(m_scene.get(), x, y, w, w / 2, h);
    case FigureType::Rhomb:
        return std::make_unique<Rhomb>(m_scene.get(), x, y, w, h);
    case FigureType::Quadrilateral:
        return std::make_unique<Quadrilateral>(m_scene.get(), x, y, w, h);
    default:
        throw std::invalid_argument("Unknown figure type");
    }
}

bool MainWindow::coordsIsCorrect(const int x, const int y) const
{
    return x >= 0 && x <= m_ui->graphicsView->width() && y >= 0
           && y <= m_ui->graphicsView->height();
}
bool MainWindow::sizeIsCorrect(const int w, const int h) const
{
    return w > 0 && h > 0 && w <= m_ui->graphicsView->width() && h <= m_ui->graphicsView->height();
}

bool MainWindow::moveIsCorrect(
    const int x, const int y, const int w, const int h, const int dx, const int dy) const
{
    // Новые координаты после перемещения
    int nem_wx = x + dx;
    int nem_wy = y + dy;

    // Проверяем, что новые координаты не выходят за пределы сцены
    bool is_x_valid = nem_wx >= 0 && (nem_wx + w) <= m_scene->width();
    bool is_y_valid = nem_wy >= 0 && (nem_wy + h) <= m_scene->height();

    return is_x_valid && is_y_valid;
}

std::tuple<int, int, int, int> MainWindow::getCorrectFigure() const
{
    const int minSize = 10;
    const int maxWidth = m_ui->graphicsView->width();
    const int maxHeight = m_ui->graphicsView->height();

    int x = 0;
    int y = 0;
    int w = 0;
    int h = 0;

    // Генерация случайных размеров
    switch (m_currentFigure->GetFigureType()) {
    case FigureType::Square:
        w = h = GetRandomNumber(minSize, std::min(maxWidth, maxHeight) / 2);
        break;
    case FigureType::Ring:
    case FigureType::Circle:
        w = h = GetRandomNumber(minSize, std::min(maxWidth, maxHeight) / 2);
        break;
    case FigureType::House:
        w = GetRandomNumber(minSize, maxWidth);
        h = GetRandomNumber(minSize, maxHeight / 2);
        break;
    default:
        w = GetRandomNumber(minSize, maxWidth / 3);
        h = GetRandomNumber(minSize, maxHeight / 3);
        break;
    }

    // Генерация случайных координат
    int maxX = m_ui->graphicsView->width() - w;
    int maxY = m_ui->graphicsView->height() - h;

    // Для дома учитываем высоту крыши
    if (m_currentFigure->GetFigureType() == FigureType::House) {
        int roofHeight = h / 2;
        maxY = std::max(0, m_ui->graphicsView->height() - (h + roofHeight));
    }

    x = GetRandomNumber(0, maxX);
    y = GetRandomNumber(0, maxY);

    return {x, y, w, h};
}

// Если из выпадающего списка выбран любой элемент, кроме пункта «Не выбрано»,
// то разрешаем перейти к окнам создания, редактирования размеров и координат
void MainWindow::onComboBoxCurrentIndexChanged(int index)
{
    clearLineEdit();
    m_ui->checkBox_all_size->setCheckState(Qt::Unchecked);
    m_ui->checkBox_all_rotate->setCheckState(Qt::Unchecked);

    if (index >= 0) {
        m_ui->stackedWidget->setCurrentIndex(1);
    }

    // Используем std::make_unique для создания объекта
    switch (index) {
    case 0:
        m_currentFigure.reset();
        m_currentFigure = nullptr;
        break;
    case 1:
        m_currentFigure = std::make_unique<Ellipse>();
        m_currentFigure.get()->SetFigureType(FigureType::Ellipse);
        break;
    case 2:
        m_currentFigure = std::make_unique<Circle>();
        m_currentFigure.get()->SetFigureType(FigureType::Circle);
        break;
    case 3:
        m_currentFigure = std::make_unique<Rectangle>();
        m_currentFigure.get()->SetFigureType(FigureType::Rectangle);
        break;
    case 4:
        m_currentFigure = std::make_unique<Square>();
        m_currentFigure.get()->SetFigureType(FigureType::Square);
        break;
    case 5:
        m_currentFigure = std::make_unique<Line>();
        m_currentFigure.get()->SetFigureType(FigureType::Line);
        break;
    case 6:
        m_currentFigure = std::make_unique<Ring>();
        m_currentFigure.get()->SetFigureType(FigureType::Ring);
        break;
    case 7:
        m_currentFigure = std::make_unique<House>();
        m_currentFigure.get()->SetFigureType(FigureType::House);
        break;
    case 8:
        m_currentFigure = std::make_unique<Trapezoid>();
        m_currentFigure.get()->SetFigureType(FigureType::Trapezoid);
        break;
    case 9:
        m_currentFigure = std::make_unique<Rhomb>();
        m_currentFigure.get()->SetFigureType(FigureType::Rhomb);
        break;
    case 10:
        m_currentFigure = std::make_unique<Quadrilateral>();
        m_currentFigure.get()->SetFigureType(FigureType::Quadrilateral);
        break;
    }
}

void MainWindow::onRandomCreate()
{
    auto [x, y, w, h] = getCorrectFigure();
    m_ui->lineEdit_count->setText(QString::number(GetRandomNumber(2, 20)));
    m_ui->lineEdit_x->setText(QString::number(x));
    m_ui->lineEdit_y->setText(QString::number(y));
    m_ui->lineEdit_w->setText(QString::number(w));
    if (m_currentFigure.get()->GetFigureType() == FigureType::Circle
        || m_currentFigure.get()->GetFigureType() == FigureType::Square) {
        m_ui->lineEdit_h->setText(QString::number(w));
    } else {
        m_ui->lineEdit_h->setText(QString::number(h));
    }
}

void MainWindow::onCreate()
{
    if (m_currentFigure != nullptr) {
        size_t count = static_cast<size_t>(m_ui->lineEdit_count->text().toInt());

        bool coords_and_size_ = !m_ui->lineEdit_x->text().isEmpty()
                                && !m_ui->lineEdit_y->text().isEmpty()
                                && !m_ui->lineEdit_w->text().isEmpty()
                                && !m_ui->lineEdit_h->text().isEmpty();

        if (count > 0 && coords_and_size_) {
            bool has_been_mistakes = false;
            for (size_t i = 0; i < count; ++i) {
                int x = m_ui->lineEdit_x->text().toInt();
                int y = m_ui->lineEdit_y->text().toInt();
                int w = m_ui->lineEdit_w->text().toInt();
                int h = m_ui->lineEdit_h->text().toInt();

                try {
                    auto nem_wfigure = createFigure(m_currentFigure->GetFigureType(), x, y, w, h);

                    if (moveIsCorrect(x, y, w, h, 0, 0)) {
                        nem_wfigure->Show();
                        std::visit(
                            [&](auto &container) { container.pusm_hback(std::move(nem_wfigure)); },
                            m_figures.value());
                    } else {
                        has_been_mistakes = true;
                    }
                }
                catch (const std::exception& e) {
                    QMessageBox::critical(this, "Ошибка", e.what());
                    return;
                }
            }

            if (has_been_mistakes) {
                QMessageBox::warning(this, "Ошибка", "Некоторые фигуры с некорректными координатами не были отображены.");
            }
        }
        else if (count > 0 && !coords_and_size_) {
            for (size_t i = 0; i < count; ++i) {
                auto [x, y, w, h] = getCorrectFigure();

                try {
                    auto nem_wfigure = createFigure(m_currentFigure->GetFigureType(), x, y, w, h);
                    nem_wfigure->Show();
                    std::visit([&](auto &container) { container.pusm_hback(std::move(nem_wfigure)); },
                               m_figures.value());
                }
                catch (const std::exception& e) {
                    QMessageBox::critical(this, "Ошибка", e.what());
                    return;
                }
            }
        }
    } else {
        createRandomFigures();
    }
    clearLineEdit();
}

void MainWindow::on_pushButton_trasm_hclicked() {
    std::visit(
        [&](auto &container) {
            if (!container.empty()) {
                bool anyDeleted = false;
                for (size_t i = 0; i < container.size(); ++i) {
                    if (m_currentFigure == nullptr
                        || container.at(i).GetFigureType() == m_currentFigure->GetFigureType()) {
                        container.Iterate(ActionType::ERASE, i);
                        --i;
                        anyDeleted = true;
                        m_ui->checkBox_all_size->setCheckState(Qt::Unchecked);
                    }
                }
                if (!anyDeleted) {
                    QMessageBox::information(this,
                                             "Информация",
                                             "Фигуры указанного типа отсутствуют для удаления.");
                }
            } else {
                QMessageBox::critical(this,
                                      "Ошибка",
                                      "Массив фигур пуст. Добавьте фигуры для удаления.");
            }
        },
        m_figures.value());
}

void MainWindow::on_pushButton_eye_clicked() {
    std::visit(
        [&](auto &container) {
            if (!container.empty()) {
                for (size_t i = 0; i < container.size(); ++i) {
                    // Если m_currentFigure == nullptr, обрабатываем все фигуры, иначе только фигуры того же типа
                    if (m_currentFigure == nullptr
                        || container.at(i).GetFigureType()
                               == m_currentFigure.get()->GetFigureType()) {
                        container.Iterate(ActionType::HIDE, i);
                    }
                }
            } else {
                QMessageBox::critical(this,
                                      "Ошибка",
                                      "Массив фигур пуст. Добавьте фигуры для обработки.");
            }
        },
        m_figures.value());
}

void MainWindow::on_pushButton_searcm_hsize_clicked() {
    std::visit(
        [&](auto &container) {
            if (!container.empty()) {
                QString index_string = m_ui->lineEdit_index_size->text();
                if (!index_string.isEmpty()) {
                    bool is_found = false;
                    size_t target_index = static_cast<size_t>(index_string.toInt() - 1);
                    size_t current_type_count = 0; // Счетчик для индекса конкретного типа

                    // Если m_currentFigure не установлен, просто выберем из всех фигур
                    for (size_t i = 0; i < container.size(); ++i) {
                        container.at(i).SetPen(QColor(QString("#7b6f5d")), 3);

                        // Проверяем, если m_currentFigure установлен, фильтруем по типу текущей фигуры
                        if (m_currentFigure == nullptr
                            || container.at(i).GetFigureType()
                                   == m_currentFigure.get()->GetFigureType()) {
                            if (current_type_count == target_index) {
                                m_ui->lineEdit_current_x->setText(
                                    QString::number(container.at(i).GetX()));
                                m_ui->lineEdit_current_y->setText(
                                    QString::number(container.at(i).GetY()));
                                m_ui->lineEdit_current_w->setText(
                                    QString::number(container.at(i).GetW()));
                                m_ui->lineEdit_current_h->setText(
                                    QString::number(container.at(i).GetH()));
                                container.at(i).SetPen(QColor(QString("#e9a000")), 5);
                                is_found = true;
                            }
                            current_type_count++; // Увеличиваем счетчик для этого типа или общего списка
                        }
                        container.at(i).Show();
                    }

                    if (!is_found) {
                        QMessageBox::warning(this, "Ошибка", "Фигура с данным индексом не найдена.");
                    }
                } else {
                    QMessageBox::warning(this, "Ошибка", "Введите корректный индекс.");
                }
            } else {
                QMessageBox::critical(this,
                                      "Ошибка",
                                      "Массив фигур пуст. Добавьте фигуры для поиска.");
            }
        },
        m_figures.value());
}

void MainWindow::on_pushButton_random_size_clicked()
{
    auto [x, y, w, h] = getCorrectFigure();
    m_ui->lineEdit_dx->setText(QString::number(x));
    m_ui->lineEdit_dy->setText(QString::number(y));
    m_ui->lineEdit_nem_ww->setText(QString::number(w));
    m_ui->lineEdit_nem_wh->setText(
        dynamic_cast<Circle *>(m_currentFigure.get()) ? QString::number(w) : QString::number(h));
}

void MainWindow::on_pushButton_ok_size_clicked()
{
    std::visit(
        [&](auto &container) {
            if (m_currentFigure != nullptr or (m_currentFigure == nullptr and !container.empty())) {
                if (container.empty()) {
                    QMessageBox::critical(this,
                                          "Ошибка",
                                          "Значение поля «Индекс» не может быть пустым.");
                    return;
                }

                // Проверка заполненности полей размеров
                bool size_fields_filled = !m_ui->lineEdit_nem_ww->text().isEmpty()
                                          && !m_ui->lineEdit_nem_wh->text().isEmpty();
                if (!size_fields_filled
                    && (!m_ui->lineEdit_nem_ww->text().isEmpty()
                        || !m_ui->lineEdit_nem_wh->text().isEmpty())) {
                    QMessageBox::warning(this,
                                         "Ошибка",
                                         "Для изменения полей Width и Height необходимо указать "
                                         "значение каждого из них.");
                    return;
                }

                // Проверка заполненности полей смещения dx и dy
                bool coord_fields_filled = !m_ui->lineEdit_dx->text().isEmpty()
                                           && !m_ui->lineEdit_dy->text().isEmpty();
                if (!coord_fields_filled
                    && (!m_ui->lineEdit_dx->text().isEmpty()
                        || !m_ui->lineEdit_dy->text().isEmpty())) {
                    QMessageBox::warning(
                        this,
                        "Ошибка",
                        "Для изменения полей dx и dy необходимо указать значение каждого из них.");
                    return;
                }

                // Если поля заполнены, считываем их значения
                int dx = coord_fields_filled ? m_ui->lineEdit_dx->text().toInt() : 0;
                int dy = coord_fields_filled ? m_ui->lineEdit_dy->text().toInt() : 0;
                int nem_ww = size_fields_filled ? m_ui->lineEdit_nem_ww->text().toInt()
                                                : container.at(0).GetW();
                int nem_wh = size_fields_filled ? m_ui->lineEdit_nem_wh->text().toInt()
                                                : container.at(0).GetH();

                // Если сейчас работаем над кругом, кольцом или квадратом, то
                // приравниваем новую ширину к новой высоте. Таким образом,
                // нам неважно, что пользователь указал в new h,
                // так как если это одна из перечисленных трёх фигур,
                // то nem_wh будет равен nem_ww, так как у таких фигур должны быть равные диаметры/высоты.
                if (m_currentFigure != nullptr) {
                    FigureType tmp = m_currentFigure.get()->GetFigureType();
                    if (tmp == FigureType::Circle || tmp == FigureType::Ring
                        || tmp == FigureType::Square) {
                        nem_wh = nem_ww;
                    }
                }

                // Проверка корректности значений
                if (size_fields_filled && !sizeIsCorrect(nem_ww, nem_wh)) {
                    QMessageBox::warning(this,
                                         "Ошибка",
                                         "Некорректный ввод полей с координатами или размерами.");
                    return;
                }

                bool has_been_mistakes = false;

                if (!m_ui->checkBox_all_size->isChecked()) {
                    bool is_found = false;
                    size_t index = static_cast<size_t>(m_ui->lineEdit_index_size->text().toInt()
                                                       - 1);
                    size_t current_type_count = 0; // Счетчик для индекса конкретного типа
                    size_t general_count = 0;

                    for (size_t i = 0; i < container.size(); ++i) {
                        container.at(i).SetPen(QColor(QString("#7b6f5d")), 3);

                        // Проверка на совпадение индекса и типа фигуры
                        if (m_currentFigure == nullptr
                            || container.at(i).GetFigureType()
                                   == m_currentFigure.get()->GetFigureType()) {
                            if (current_type_count == index) {
                                if (moveIsCorrect(container.at(i).GetX(),
                                                  container.at(i).GetY(),
                                                  nem_ww,
                                                  nem_wh,
                                                  dx,
                                                  dy)) {
                                    if (coord_fields_filled) {
                                        container.Iterate(ActionType::MOVE, general_count, dx, dy);
                                    }
                                    if (size_fields_filled) {
                                        container.at(i).SetSize(nem_ww, nem_wh);
                                    }
                                    m_ui->lineEdit_current_x->setText(
                                        QString::number(container.at(i).GetX()));
                                    m_ui->lineEdit_current_y->setText(
                                        QString::number(container.at(i).GetY()));
                                    m_ui->lineEdit_current_w->setText(
                                        QString::number(container.at(i).GetW()));
                                    m_ui->lineEdit_current_h->setText(
                                        QString::number(container.at(i).GetH()));
                                } else {
                                    has_been_mistakes = true;
                                }
                                container.at(i).SetPen(QColor(QString("#e9a000")), 5);
                                is_found = true;
                            }
                            ++current_type_count;
                        }
                        container.at(i).Show();
                        ++general_count;
                    }

                    if (!is_found) {
                        QMessageBox::warning(this,
                                             "Ошибка",
                                             "Фигура с номером " + QString::number(index + 1)
                                                 + " не найдена.");
                    }
                } else {
                    for (size_t i = 0; i < container.size(); ++i) {
                        // Проверка на совпадение типа фигуры
                        if (m_currentFigure == nullptr
                            || typeid(container.at(i)) == typeid(*m_currentFigure)) {
                            // Проверяем, будет ли корректна конкретная фигура m_figures.value().at(i),
                            // если в ней поменять X, Y, Width или Height. Если хоть один будет =false,
                            // то в конце программы выйдет уведомление, что над некоторыми фигурами не были выполнены операции из за не пройденных тестов на корректность
                            bool result1 = moveIsCorrect(container.at(i).GetX(),
                                                         container.at(i).GetY(),
                                                         container.at(i).GetW(),
                                                         container.at(i).GetH(),
                                                         dx,
                                                         dy);
                            bool result2 = moveIsCorrect(container.at(i).GetX(),
                                                         container.at(i).GetY(),
                                                         nem_ww,
                                                         nem_wh,
                                                         dx,
                                                         dy);

                            if (coord_fields_filled and result1) {
                                container.Iterate(ActionType::MOVE, i, dx, dy);
                            }
                            if (size_fields_filled and result2) {
                                container.at(i).SetSize(nem_ww, nem_wh);
                            }
                            if (!result1 || !result2) {
                                continue;
                            }
                        }
                    }
                }

                if (has_been_mistakes) {
                    QMessageBox::warning(
                        this,
                        "Ошибка",
                        "Некоторые фигуры с некорректными координатами не были отображены.");
                }
            } else {
                QMessageBox::critical(this,
                                      "Ошибка",
                                      "Невозможно выполнить создание. Выберите тип фигуры.");
            }
        },
        m_figures.value());
}

void MainWindow::onCheckBoxAllSizeStateChanged(int arg1)
{
    std::visit(
        [&](auto &container) {
            bool is_found = false;
            switch (arg1) {
            case Qt::Checked:
                for (size_t i = 0; i < container.size(); ++i) {
                    auto figure = container.Get(i);

                    // Если m_currentFigure равен nullptr, выделяем все фигуры
                    if (m_currentFigure == nullptr) {
                        figure->SetPen(QColor(QString("#e9a000")), 5);
                        is_found = true;
                    }
                    // Иначе выделяем только те фигуры, которые соответствуют типу m_currentFigure
                    else if (typeid(*figure) == typeid(*m_currentFigure)) {
                        figure->SetPen(QColor(QString("#e9a000")), 5);
                        is_found = true;
                    }

                    figure->Show();
                }
                // Если выбран чек-бокс «Все», значит запрещаем осуществлять ввод индекса конкретной фигуры
                // до тех пор, пока чек-бокс не перейдёт в состояние Qt::Unchecked
                m_ui->lineEdit_index_size->setReadOnly(true);
                clearLineEdit();

                if (!is_found) {
                    QMessageBox::warning(this,
                                         "Фигуры не выделены",
                                         "Проверьте схождение выбранного типа фигуры с тем типом, "
                                         "что в данный момент находится на холсте.");
                    m_ui->checkBox_all_size->setCheckState(Qt::Unchecked);
                }
                break;

            case Qt::Unchecked:
                // Сбрасываем стиль для всех фигур
                for (size_t i = 0; i < container.size(); ++i) {
                    container.at(i).SetPen(QColor(QString("#7b6f5d")), 3);
                    container.at(i).Show();
                }
                // Снова разрешаем ввод в индекс фигуры для поиска, так как работа идёт не над всеми фигурами в массиве,
                // а над конкретной
                m_ui->lineEdit_index_size->setReadOnly(false);
                break;
            }
        },
        m_figures.value());
}

void MainWindow::on_pushButton_searcm_hfor_rotate_clicked()
{
    std::visit(
        [&](auto &container) {
            if (!container.empty()) {
                QString index_string = m_ui->lineEdit_rotate->text();
                if (!index_string.isEmpty()) {
                    bool is_found = false;
                    size_t target_index = static_cast<size_t>(index_string.toInt() - 1);
                    size_t current_type_count = 0; // Счетчик для индекса конкретного типа

                    // Если m_currentFigure не установлен, просто выберем из всех фигур
                    for (size_t i = 0; i < container.size(); ++i) {
                        container.at(i).SetPen(QColor(QString("#7b6f5d")), 3);

                        // Проверяем, если m_currentFigure установлен, фильтруем по типу текущей фигуры
                        if (m_currentFigure == nullptr
                            || container.at(i).GetFigureType()
                                   == m_currentFigure.get()->GetFigureType()) {
                            if (current_type_count == target_index) {
                                container.at(i).SetPen(QColor(QString("#e9a000")), 5);
                                is_found = true;
                            }
                            current_type_count++; // Увеличиваем счетчик для этого типа или общего списка
                        }
                        container.Iterate(ActionType::SHOW);
                    }

                    if (!is_found) {
                        QMessageBox::warning(this, "Ошибка", "Фигура с данным индексом не найдена.");
                    }
                } else {
                    QMessageBox::warning(this, "Ошибка", "Введите корректный индекс.");
                }
            } else {
                QMessageBox::critical(this,
                                      "Ошибка",
                                      "Массив фигур пуст. Добавьте фигуры для поиска.");
            }
        },
        m_figures.value());
}

void MainWindow::onCheckBoxAllRotateStateChanged(int arg1)
{
    std::visit(
        [&](auto &container) {
            bool is_found = false;
            switch (arg1) {
            case Qt::Checked:
                for (size_t i = 0; i < container.size(); ++i) {
                    auto figure = container.Get(i);

                    // Если m_currentFigure равен nullptr, выделяем все фигуры
                    if (m_currentFigure == nullptr) {
                        figure->SetPen(QColor(QString("#e9a000")), 5);
                        is_found = true;
                    }
                    // Иначе выделяем только те фигуры, которые соответствуют типу m_currentFigure
                    else if (typeid(*figure) == typeid(*m_currentFigure)) {
                        figure->SetPen(QColor(QString("#e9a000")), 5);
                        is_found = true;
                    }
                    figure->Show();
                }
                // Если выбран чек-бокс «Все», значит запрещаем осуществлять ввод индекса конкретной фигуры
                // до тех пор, пока чек-бокс не перейдёт в состояние Qt::Unchecked
                m_ui->lineEdit_rotate->setReadOnly(true);
                clearLineEdit();

                if (!is_found) {
                    QMessageBox::warning(this,
                                         "Фигуры не выделены",
                                         "Проверьте схождение выбранного типа фигуры с тем типом, "
                                         "что в данный момент находится на холсте.");
                    m_ui->checkBox_all_size->setCheckState(Qt::Unchecked);
                }
                break;

            case Qt::Unchecked:
                // Сбрасываем стиль для всех фигур
                for (size_t i = 0; i < container.size(); ++i) {
                    container.at(i).SetPen(QColor(QString("#7b6f5d")), 3);
                    container.at(i).Show();
                }
                // Снова разрешаем ввод в индекс фигуры для поиска, так как работа идёт не над всеми фигурами в массиве,
                // а над конкретной
                m_ui->lineEdit_rotate->setReadOnly(false);
                break;
            }
        },
        m_figures.value());
}

void MainWindow::onRotateFigure()
{
    std::visit(
        [&](auto &container) {
            if (container.empty()) {
                QMessageBox::critical(this,
                                      "Ошибка",
                                      "Массив фигур пуст. Добавьте фигуры для поворота.");
                return;
            }

            // Если выбран чек-бокс "Все фигуры"
            if (m_ui->checkBox_all_rotate->isChecked()) {
                for (size_t i = 0; i < container.size(); ++i) {
                    // Проверяем, совпадает ли тип фигуры с текущим выбранным типом (если m_currentFigure не nullptr)
                    if (m_currentFigure == nullptr
                        || container.at(i).GetFigureType() == m_currentFigure->GetFigureType()) {
                        container.at(i).Rotate(-90);
                    }
                }
            }
            // Если выбран конкретный индекс
            else if (!m_ui->lineEdit_rotate->text().isEmpty()) {
                size_t target_index = static_cast<size_t>(m_ui->lineEdit_rotate->text().toInt() - 1);
                size_t current_type_count = 0; // Счетчик для индекса конкретного типа

                for (size_t i = 0; i < container.size(); ++i) {
                    // Проверяем, совпадает ли тип фигуры с текущим выбранным типом (если m_currentFigure не nullptr)
                    if (m_currentFigure == nullptr
                        || container.at(i).GetFigureType() == m_currentFigure->GetFigureType()) {
                        if (current_type_count == target_index) {
                            container.at(i).Rotate(-90);
                            break;
                        }
                        current_type_count++;
                    }
                }
            }
        },
        m_figures.value());
}

// void MainWindow::on_pushButton_rotate_right_clicked()
// {
//     std::visit(
//         [&](auto &container) {
//             if (container.empty()) {
//                 QMessageBox::critical(this,
//                                       "Ошибка",
//                                       "Массив фигур пуст. Добавьте фигуры для поворота.");
//                 return;
//             }

//             // Если выбран чек-бокс "Все фигуры"
//             if (m_ui->checkBox_all_rotate->isChecked()) {
//                 for (size_t i = 0; i < container.size(); ++i) {
//                     // Проверяем, совпадает ли тип фигуры с текущим выбранным типом (если m_currentFigure не nullptr)
//                     if (m_currentFigure == nullptr
//                         || container.at(i).GetFigureType() == m_currentFigure->GetFigureType()) {
//                         container.at(i).Rotate(90);
//                     }
//                 }
//             }
//             // Если выбран конкретный индекс
//             else if (!m_ui->lineEdit_rotate->text().isEmpty()) {
//                 size_t target_index = static_cast<size_t>(m_ui->lineEdit_rotate->text().toInt() - 1);
//                 size_t current_type_count = 0; // Счетчик для индекса конкретного типа

//                 for (size_t i = 0; i < container.size(); ++i) {
//                     // Проверяем, совпадает ли тип фигуры с текущим выбранным типом (если m_currentFigure не nullptr)
//                     if (m_currentFigure == nullptr
//                         || container.at(i).GetFigureType() == m_currentFigure->GetFigureType()) {
//                         if (current_type_count == target_index) {
//                             container.at(i).Rotate(90);
//                             break;
//                         }
//                         current_type_count++;
//                     }
//                 }
//             }
//         },
//         m_figures.value());
// }

int GetRandomNumber(const int min, const int max) {
    static std::mt19937 engine{ std::random_device{}() };
    std::uniform_int_distribution<int> distribution(min, max);
    return distribution(engine);
}
