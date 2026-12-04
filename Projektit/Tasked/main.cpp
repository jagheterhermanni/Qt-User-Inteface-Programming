#include "tasked.h"
#include <QFile>
#include <QApplication>
#include <QStyleHints>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    // Sets same style to all machines, so no problems with style on any platform
    a.setStyle("Fusion");
    // This sets all widgets base color scheme to light, so I dont
    // have to manually set the colors to every widget in styles.qss
    a.styleHints()->setColorScheme(Qt::ColorScheme::Light);

    // Check which path to the styles.qss will be put in use.
    const QStringList candidates = {
        ":/styles.qss", //built into the program
#ifdef TASKED_PROJECT_DIR
        QString::fromUtf8(TASKED_PROJECT_DIR) + "/styles.qss" //file in the project folder
#endif
    };

    bool loaded = false;
    for (const QString &path : candidates) {
        QFile f(path);
        if (f.open(QFile::ReadOnly)) {
            a.setStyleSheet(QString::fromUtf8(f.readAll()));
            loaded = true;
            break;
        }
    }
    if (!loaded)
        qWarning("Could not load style.qss from any location");

    Tasked w;
    w.show();
    return QApplication::exec();
}
