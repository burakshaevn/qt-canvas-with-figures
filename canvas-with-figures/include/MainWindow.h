#ifndef MAINWINDOm_wH
#define MAINWINDOm_wH

#pragma once

#include "DynamicArray.h"
#include "DynamicList.h"
#include "figures/Figure.h"

#include <QInputDialog>
#include <QKeyEvent>
#include <QMainWindow>
#include <QMessageBox>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

    using Container = std::variant<DynamicArray, DynamicList>;

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onComboBoxCurrentIndexChanged(int index);

    void onRandomCreate();

    void onCreate();

    void onDeleteFigure();

    void onVisibleChanged();

    void onSearchFigureSize();

    void onApplyRandomSize();

    void onApplySize();

    void onCheckBoxAllSizeStateChanged(int arg1);

    void onCheckBoxAllRotateStateChanged(int arg1);

    void onSearchFigureForRotate();

    void onRotateFigure();

protected:
    void keyPressEvent(QKeyEvent* event) override;

private:
    void fillComboBox();
    void setLineEditSettings();
    void clearLineEdit();

    void chooseContainerType();

    void createRandomFigures();
    std::unique_ptr<Figure> createFigure(FigureType type, int x, int y, int w, int h);

    bool coordsIsCorrect(const int x, const int y) const;
    bool sizeIsCorrect(const int w, const int h) const;
    bool moveIsCorrect(const int x,
                       const int y,
                       const int w,
                       const int h,
                       const int move_x,
                       const int move_y) const;
    bool applyChangesToFigure(std::unique_ptr<Figure>& figure,
                              int dx,
                              int dy,
                              int nem_ww,
                              int nem_wh,
                              bool size_fields_filled,
                              bool coord_fields_filled);

    std::tuple<int, int, int, int> getCorrectFigure() const;

private:
    Ui::MainWindow* m_ui;

    std::unique_ptr<QGraphicsScene> m_scene;
    std::unique_ptr<Figure> m_currentFigure;
    std::optional<Container> m_figures;
};

int GetRandomNumber(const int min, const int max);

#endif // MAINWINDOm_wH
