#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickWindow>
#include <QSettings>
#include <QtQml/qqmlextensionplugin.h>
#include "core/ClusterApp.h"
#include "core/MenuController.h"
#include "sim/KeyboardInput.h"
#include "sim/SimulatorSource.h"
#include <QQmlContext>

Q_IMPORT_QML_PLUGIN(ClusterPlugin)

int main(int argc, char* argv[])
{
    QGuiApplication app(argc, argv);
    QGuiApplication::setOrganizationName("E46Cluster");
    QGuiApplication::setApplicationName("Cluster");

    QSettings store;
    ClusterApp cluster(findThemesDir(app.arguments()), &store);

    KeyboardInput keyboard;
    app.installEventFilter(&keyboard);
    QObject::connect(&keyboard, &KeyboardInput::pressed, cluster.menu(), &MenuController::handle);

#ifdef CLUSTER_SIMULATOR
    SimulatorSource sim(cluster.vehicle()); // declared before the engine so it outlives QML
#endif
    QQmlApplicationEngine engine;
    cluster.exposeTo(engine);
    engine.load(QUrl(QStringLiteral("qrc:/qt/qml/Cluster/Main.qml")));
    if (engine.rootObjects().isEmpty())
        return 1;

#ifdef CLUSTER_SIMULATOR
    engine.rootContext()->setContextProperty("sim", &sim);
    if (!app.arguments().contains(QStringLiteral("--no-sim")))
        engine.load(QUrl(QStringLiteral("qrc:/qt/qml/Cluster/SimulatorPanel.qml")));
#endif
    if (app.arguments().contains(QStringLiteral("--fullscreen")))
        if (auto* window = qobject_cast<QQuickWindow*>(engine.rootObjects().first()))
            window->showFullScreen();
    return app.exec();
}
