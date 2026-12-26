#include "saludo/saludo.h"
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>

int main(int argc, char* argv[]) {
    QGuiApplication app(argc, argv);
    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("saludo", QString::fromStdString(saludo()));
    engine.loadFromModule("gestionDeComponestesModulo", "Main");
    if (engine.rootObjects().isEmpty()) return 1;
    return app.exec();
}
