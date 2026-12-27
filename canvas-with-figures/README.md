# Canvas with figures

Qt Widgets приложение для работы с примитивами на `QGraphicsScene`.

## Сборка

```bash
cmake -S . -B build
cmake --build build
```

Проект поддерживает Qt 5 и Qt 6 и использует C++23.

## Структура

- `MainWindow` связывает виджеты, сцену и выбранный контейнер фигур.
- `FigureFactory` создаёт фигуры и предоставляет `availableTypes()` и `typeName()` — каталог типов можно использовать для будущего дерева.
- `FigureContainer` — общий интерфейс для `DynamicArray` и `DynamicList`.
- `DynamicArray` и `DynamicList` реализуют хранилище фигур; выбор контейнера доступен в левой панели, а смена блокируется при непустом холсте.
- `FigureStyle` централизует цвета и толщину пера.

## Интерфейс

`MainWindow.ui` построен на layouts, `QSplitter` и `QScrollArea`:

- `leftScrollArea` — прокручиваемая вниз левая область; внутри неё `leftPanel` содержит `QTreeView`, видимый выбор `DynamicArray`/`DynamicList`, счётчик фигур и панели создания, изменения размеров и поворота;
- `workspace` содержит заголовок холста и `QGraphicsView`; Startup-диалог выбора контейнера больше не используется.

Дерево заполняется через `QStandardItemModel`: тип фигуры хранится в роли `Qt::UserRole`, а выбор обрабатывается через `QItemSelectionModel::currentChanged`.

## Стили и иконки

- `resources/qss/` содержит отдельные QSS-файлы для используемых типов виджетов; виджетные стили находятся в `resources/qss/widgets/`.
- `StyleLoader` только читает эти файлы из Qt-ресурсов и передаёт полученную строку в `QApplication::setStyleSheet()` — собственный QSS-парсер не используется.
- `resources/icons/` содержит современные SVG-иконки; все они зарегистрированы в `resources/resources_file.qrc`.
