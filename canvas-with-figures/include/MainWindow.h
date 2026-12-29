#ifndef MAIN_WINDOW_H
#define MAIN_WINDOW_H

#include "DynamicArray.h"
#include "DynamicList.h"
#include "FigureContainer.h"

#include <QGraphicsScene>
#include <QMainWindow>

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

class QEvent;
class QKeyEvent;
class QLineEdit;
class QResizeEvent;

class MainWindow : public QMainWindow
{
    Q_OBJECT

    using Container = std::variant<DynamicArray, DynamicList>;

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;

private slots:
    void onContainerTypeChanged(int index);
    void onFigureTypeChanged(int index);
    void onRandomCreate();
    void onCreate();
    void onDeleteFigures();
    void onToggleVisibility();
    void onRandomSize();
    void onApplySize();
    void onAllSizeChanged(int state);
    void onAllRotateChanged(int state);
    void onRotateLeft();
    void onRotateRight();
    void onFigureListRowChanged(int row);
    void onPreviousFigure();
    void onNextFigure();
    void onClearFigureSelection();

private:
    FigureContainer& container();

    void fillFigureTypeFilter();
    void fillFigureTypeTree();
    void syncFigureTypeTreeSelection(int index);
    void connectUi();
    void initializeContainer();
    void refreshFigureList();
    void selectFigure(std::size_t index);
    void clearFigureSelection();
    void updateFigureListSelection();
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

    void rotateSelectedFigures(int degrees);
    void scheduleCanvasFit();

    std::unique_ptr<Ui::MainWindow> m_ui;
    QGraphicsScene m_scene;
    std::optional<FigureType> m_selectedFigureType;
    std::optional<std::size_t> m_selectedFigureIndex;
    std::optional<Container> m_figures;
    int m_containerIndex = 0;
    bool m_canvasFitPending = false;
};

#endif // MAIN_WINDOW_H
