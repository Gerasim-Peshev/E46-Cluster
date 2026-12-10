#pragma once
#include <QDir>
#include <QFile>
#include <QString>

// Writes the four built-in theme ids as minimal theme folders under root.
inline void writeTestThemes(const QString& root)
{
    struct T { const char* id; const char* name; const char* zone; };
    const T themes[] = { { "car-data", "Car data", "none" }, { "carplay-only", "CarPlay only", "full" },
                         { "map-center", "Map centre", "center" }, { "rpm-center", "RPM centre", "right" } };
    for (const T& t : themes) {
        const QString dir = root + "/" + t.id;
        QDir().mkpath(dir);
        QFile j(dir + "/theme.json");
        j.open(QIODevice::WriteOnly);
        j.write(QByteArray("{\"id\":\"") + t.id + "\",\"name\":\"" + t.name + "\",\"carplayZone\":\"" + t.zone
                + "\",\"entry\":\"Theme.qml\"}");
        QFile q(dir + "/Theme.qml");
        q.open(QIODevice::WriteOnly);
        q.write("import QtQuick\nItem { objectName: \"theme-" + QByteArray(t.id) + "\" }\n");
    }
}
