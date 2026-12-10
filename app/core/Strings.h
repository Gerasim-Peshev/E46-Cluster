#pragma once
#include <QJsonObject>
#include <QObject>
#include <QString>

class Settings;

// UI text in English and Bulgarian. Missing Bulgarian text falls back to English, then to the key.
class Strings : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString language READ language WRITE setLanguage NOTIFY languageChanged)
    // Bump on every language change; QML bindings read it so they re-evaluate t().
    Q_PROPERTY(int revision READ revision NOTIFY languageChanged)
public:
    explicit Strings(QObject* parent = nullptr); // loads :/i18n/en.json and :/i18n/bg.json
    Strings(QJsonObject en, QJsonObject bg, QObject* parent = nullptr);

    QString language() const { return m_language; }
    void setLanguage(const QString& code);
    int revision() const { return m_revision; }

    Q_INVOKABLE QString t(const QString& key) const;

signals:
    void languageChanged();

private:
    QJsonObject m_en;
    QJsonObject m_bg;
    QString m_language = QStringLiteral("en");
    int m_revision = 0;
};

// Keeps strings->language() equal to settings->language().
void bindLanguage(Settings* settings, Strings* strings);
