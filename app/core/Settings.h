#pragma once
#include <QObject>
#include <QString>
#include "Units.h"

class QSettings;

// User settings, written through to disk on every change.
class Settings : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString themeId READ themeId WRITE setThemeId NOTIFY themeIdChanged)
    Q_PROPERTY(QString language READ language WRITE setLanguage NOTIFY languageChanged)
    Q_PROPERTY(Units::Speed speedUnit READ speedUnit WRITE setSpeedUnit NOTIFY speedUnitChanged)
    Q_PROPERTY(Units::Temp tempUnit READ tempUnit WRITE setTempUnit NOTIFY tempUnitChanged)
public:
    explicit Settings(QSettings* store, QObject* parent = nullptr);

    QString themeId() const { return m_themeId; }
    QString language() const { return m_language; }
    Units::Speed speedUnit() const { return m_speedUnit; }
    Units::Temp tempUnit() const { return m_tempUnit; }

    void setThemeId(const QString& id);
    void setLanguage(const QString& code); // only "en" or "bg"
    void setSpeedUnit(Units::Speed unit);
    void setTempUnit(Units::Temp unit);

    Q_INVOKABLE void cycleLanguage();
    Q_INVOKABLE void cycleSpeedUnit();
    Q_INVOKABLE void cycleTempUnit();

signals:
    void themeIdChanged();
    void languageChanged();
    void speedUnitChanged();
    void tempUnitChanged();

private:
    QSettings* m_store;
    QString m_themeId;
    QString m_language;
    Units::Speed m_speedUnit;
    Units::Temp m_tempUnit;
};
