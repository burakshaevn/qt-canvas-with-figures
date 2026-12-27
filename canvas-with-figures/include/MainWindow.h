#ifndef MAIN_WINDOW_H
#define MAIN_WINDOW_H

#include "DynamicArray.h"
#include "DynamicList.h"
#include "FigureContainer.h"

#include <QGraphicsScene>
#include <QMainWindow>
#include <QModelIndex>

#include <cstddef>
#include <memory>
#include <optional>
#include <tuple>
#include <variant>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class QKeyEvent;
class QResizeEvent;

class MainWindow : public QMainWindow
{
    Q_OBJECT

    using Container = std::variant<DynamicArray, DynamicList>;

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

protected:
    void keyPressEvent(QKeyEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;

private slots:
    void onContainerTypeChanged(int index);
    void onFigureTypeChanged(const QModelIndex& index);
    void onRandomCreate();
    void onCreate();
    void onDeleteFigures();
    void onToggleVisibility();
    void onSearchFigureSize();
    void onRandomSize();
    void onApplySize();
    void onAllSizeChanged(int state);
    void onSearchFigureForRotate();
    void onAllRotateChanged(int state);
    void onRotateLeft();
    void onRotateRight();

private:
    FigureContainer& container();

    void fillFigureTree();
    void connectUi();
    void initializeContainer();
    void updateFigureCount();
    void setLineEditSettings();
    void clearInputFields();
    void clearCurrentFigureInfo();
    void resetFigurePens();
    void showFigureInfo(const Figure& figure);

    void createRandomFigures();
    bool createAndAddFigure(FigureType type, int x, int y, int w, int h);

    [[nodiscard]] bool figureFits(int x, int y, int w, int h) const;
    [[nodiscard]] bool sizeIsValid(int w, int h) const;
    [[nodiscard]] bool moveIsValid(int x, int y, int w, int h, int dx, int dy) const;
    [[nodiscard]] std::tuple<int, int, int, int> randomFigureGeometry(FigureType type) const;
    [[nodiscard]] std::optional<std::size_t> findFigureIndex(int oneBasedIndex);

    void rotateSelectedFigures(int degrees);

    std::unique_ptr<Ui::MainWindow> m_ui;
    QGraphicsScene m_scene;
    std::optional<FigureType> m_selectedFigureType;
    std::optional<Container> m_figures;
    int m_containerIndex = 0;
};

#endif // MAIN_WINDOW_H
