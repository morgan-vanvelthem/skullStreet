//================================================================================
// Titre : settingsmanager.h
// Description : Détails de la classe SettingsManager
//================================================================================

#ifndef SETTINGSMANAGER_H
#define SETTINGSMANAGER_H

#include <QObject>

class SettingsManager : public QObject
{
    Q_OBJECT
public:
    static SettingsManager& instance() {
        static SettingsManager _instance;
        return _instance;
    }

    int volume() const { return m_volume; }
    void setVolume(int vol) {
        if (vol != m_volume) {
            m_volume = vol;
            emit volumeChanged(m_volume);
        }
    }

signals:
    void volumeChanged(int newVolume);

private:
    explicit SettingsManager(QObject *parent = nullptr) : QObject(parent), m_volume(50) {}
    ~SettingsManager() = default;

    SettingsManager(const SettingsManager&) = delete;
    SettingsManager& operator=(const SettingsManager&) = delete;

    int m_volume;
};

#endif // SETTINGSMANAGER_H
