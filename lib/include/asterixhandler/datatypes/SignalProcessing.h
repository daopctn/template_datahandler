#ifndef SIGNALPROCESSING_H
#define SIGNALPROCESSING_H

#include <cstdint>

/**
 * @brief Domain data type for signal/service processing data.
 *
 * Used with ASTERIX Categories 002 (Service Messages), 008 (Weather),
 * and 010 (Surface Movement/SMR).
 *
 * Fields:
 *   - Sensor identification (SAC/SIC)
 *   - Time of day
 *   - Antenna speed (rotation period)
 *   - Sector number
 *   - Target position (Cartesian X/Y)
 *   - Target size
 *   - Detection mode
 */
class SignalProcessing
{
public:
    SignalProcessing();

    // --- Setters ---
    void setSensorId(uint8_t sac, uint8_t sic);
    void setTimeOfDay(double seconds);
    void setAntennaSpeed(double secondsPerRevolution);
    void setSectorNumber(double degrees);
    void setMessageType(uint8_t type);
    void setTargetPosition(double x, double y);
    void setTargetSize(double length, double width);
    void setDetectionMode(uint8_t mode);

    // --- Getters ---
    uint8_t sac() const { return m_sac; }
    uint8_t sic() const { return m_sic; }
    double timeOfDay() const { return m_timeOfDay; }
    double antennaSpeed() const { return m_antennaSpeed; }
    double sectorNumber() const { return m_sectorNumber; }
    uint8_t messageType() const { return m_messageType; }
    double positionX() const { return m_posX; }
    double positionY() const { return m_posY; }
    double targetLength() const { return m_targetLength; }
    double targetWidth() const { return m_targetWidth; }
    uint8_t detectionMode() const { return m_detectionMode; }

private:
    uint8_t m_sac = 0;
    uint8_t m_sic = 0;
    double m_timeOfDay = 0.0;
    double m_antennaSpeed = 0.0;
    double m_sectorNumber = 0.0;
    uint8_t m_messageType = 0;
    double m_posX = 0.0;
    double m_posY = 0.0;
    double m_targetLength = 0.0;
    double m_targetWidth = 0.0;
    uint8_t m_detectionMode = 0;
};

#endif // SIGNALPROCESSING_H
