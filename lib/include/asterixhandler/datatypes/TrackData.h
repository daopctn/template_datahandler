#ifndef TRACKDATA_H
#define TRACKDATA_H

#include <cstdint>
#include <QString>

/**
 * @brief Domain data type for multi-sensor fused track data.
 *
 * Used with ASTERIX Category 062 (System Track Data).
 *
 * Fields:
 *   - Sensor identification (SAC/SIC)
 *   - Position (WGS-84 lat/lon and Cartesian X/Y)
 *   - Velocity (Cartesian Vx/Vy)
 *   - Acceleration (Ax/Ay)
 *   - Track number and Mode 3/A
 *   - Callsign
 *   - Altitude (measured FL, barometric, geometric)
 *   - Rate of climb/descent
 *   - Timestamp
 */
class TrackData
{
public:
    TrackData();

    // --- Setters ---
    void setSensorId(uint8_t sac, uint8_t sic);
    void setTimestamp(double secondsSinceMidnight);
    void setPositionWGS84(double latitude, double longitude);
    void setPositionCartesian(double xMeters, double yMeters);
    void setVelocity(double vxMs, double vyMs);
    void setAcceleration(double axMs2, double ayMs2);
    void setTrackNumber(uint16_t trackNum);
    void setMode3A(uint16_t squawk);
    void setCallsign(const QString& callsign);
    void setMeasuredFlightLevel(double fl);
    void setBarometricAltitude(double fl);
    void setGeometricAltitude(double feet);
    void setRateOfClimb(double ftPerMin);

    // --- Getters ---
    uint8_t sac() const { return m_sac; }
    uint8_t sic() const { return m_sic; }
    double timestamp() const { return m_timestamp; }
    double latitude() const { return m_latitude; }
    double longitude() const { return m_longitude; }
    double positionX() const { return m_posX; }           // meters
    double positionY() const { return m_posY; }           // meters
    double velocityX() const { return m_velX; }           // m/s
    double velocityY() const { return m_velY; }           // m/s
    double accelerationX() const { return m_accX; }       // m/s²
    double accelerationY() const { return m_accY; }       // m/s²
    uint16_t trackNumber() const { return m_trackNumber; }
    uint16_t mode3A() const { return m_mode3A; }
    QString callsign() const { return m_callsign; }
    double measuredFlightLevel() const { return m_measuredFL; }
    double barometricAltitude() const { return m_baroAlt; }    // FL
    double geometricAltitude() const { return m_geoAlt; }      // feet
    double rateOfClimb() const { return m_rateOfClimb; }       // ft/min

private:
    uint8_t m_sac = 0;
    uint8_t m_sic = 0;
    double m_timestamp = 0.0;
    double m_latitude = 0.0;
    double m_longitude = 0.0;
    double m_posX = 0.0;
    double m_posY = 0.0;
    double m_velX = 0.0;
    double m_velY = 0.0;
    double m_accX = 0.0;
    double m_accY = 0.0;
    uint16_t m_trackNumber = 0;
    uint16_t m_mode3A = 0;
    QString m_callsign;
    double m_measuredFL = 0.0;
    double m_baroAlt = 0.0;
    double m_geoAlt = 0.0;
    double m_rateOfClimb = 0.0;
};

#endif // TRACKDATA_H
