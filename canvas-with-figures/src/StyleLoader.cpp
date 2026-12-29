#include "StyleLoader.h"

#include <QApplication>
#include <QDebug>
#include <QFile>
#include <QStringList>

namespace {

const QStringList& styleFiles()
{
    static const QStringList files = {
        QStringLiteral(":/qss/QMainWindow.qss"),
        QStringLiteral(":/qss/QWidget.qss"),
        QStringLiteral(":/qss/widgets/QGroupBox.qss"),
        QStringLiteral(":/qss/widgets/QLabel.qss"),
        QStringLiteral(":/qss/widgets/QLineEdit.qss"),
        QStringLiteral(":/qss/widgets/QCheckBox.qss"),
        QStringLiteral(":/qss/widgets/QComboBox.qss"),
        QStringLiteral(":/qss/widgets/QPushButton.qss"),
        QStringLiteral(":/qss/widgets/QTabWidget.qss"),
        QStringLiteral(":/qss/widgets/QTabBar.qss"),
        QStringLiteral(":/qss/widgets/QStackedWidget.qss"),
        QStringLiteral(":/qss/widgets/QTreeView.qss"),
        QStringLiteral(":/qss/widgets/QListWidget.qss"),
        QStringLiteral(":/qss/widgets/QGraphicsView.qss"),
        QStringLiteral(":/qss/widgets/QSplitter.qss"),
        QStringLiteral(":/qss/widgets/QScrollArea.qss"),
        QStringLiteral(":/qss/widgets/QScrollBar.qss"),
        QStringLiteral(":/qss/widgets/QStatusBar.qss"),
    };
    return files;
}

} // namespace

void StyleLoader::apply(QApplication& application)
{
    // This is deliberately only a file reader. Qt performs all QSS parsing.
    QString combinedStylesheet;
    for (const QString& path : styleFiles()) {
        QFile file(path);
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            qWarning() << "Unable to load Qt style sheet" << path << file.errorString();
            continue;
        }

        combinedStylesheet += QString::fromUtf8(file.readAll());
        combinedStylesheet += QLatin1Char('\n');
    }

    application.setStyleSheet(combinedStylesheet);
}
