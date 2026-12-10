#pragma once
#include <QObject>
#include <QString>
#include <QVariantList>
#include "Buttons.h"

class Settings;
class Strings;
class ThemeRegistry;

// The steering-wheel menu (option A): R/T opens / goes back, Voice moves / selects.
class MenuController : public QObject {
    Q_OBJECT
    Q_PROPERTY(bool open READ isOpen NOTIFY openChanged)
    Q_PROPERTY(QString level READ level NOTIFY levelChanged)
    Q_PROPERTY(QVariantList items READ items NOTIFY itemsChanged)
    Q_PROPERTY(int focusIndex READ focusIndex NOTIFY focusIndexChanged)
    Q_PROPERTY(QString title READ title NOTIFY itemsChanged)
public:
    MenuController(Settings* settings, Strings* strings, ThemeRegistry* registry, QObject* parent = nullptr);

    bool isOpen() const { return m_open; }
    QString level() const { return m_level; }
    QVariantList items() const { return m_items; }
    int focusIndex() const { return m_focus; }
    QString title() const;

    Q_INVOKABLE void handle(Input::Button button, Input::Press press);

signals:
    void openChanged();
    void levelChanged();
    void itemsChanged();
    void focusIndexChanged();
    void themeSelected(const QString& id);
    void carPlayOnlyToggled();
    void restartRequested();

private:
    void setOpen(bool open);
    void setLevel(const QString& level, int focus);
    void setFocus(int index);
    void activate();
    void back();
    void rebuild();
    QString focusedId() const;

    Settings* m_settings;
    Strings* m_strings;
    ThemeRegistry* m_registry;
    bool m_open = false;
    QString m_level = QStringLiteral("root");
    QVariantList m_items;
    int m_focus = 0;
};
