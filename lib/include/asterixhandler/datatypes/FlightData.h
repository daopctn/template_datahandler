#ifndef FLIGHTDATA_H
#define FLIGHTDATA_H

#include <cstdint>

/**
 * @brief Domain data type for ADS-B flight data.
 *
 * Used with ASTERIX Category 021 (ADS-B Target Reports).
 *
 * Fields:
 *   - ICAO 24-bit target address
 *   - WGS-84 position (latitude/longitude)
 *   - Ground velocity (speed + heading)
 *   - Altitude (flight level + geometric height)
 *   - Timestamp
 */
class FlightData
{
public:
    FlightData();

    // --- Setters ---
    void setTargetAddress(uint32_t icaoAddress);
    void setPosition(double latitude, double longitude);
    void setVelocity(double groundSpeedKnots, double headingDegrees);
    void setFlightLevel(double fl);
    void setGeometricHeight(double feet);
    void setTimestamp(double secondsSinceMidnight);
    void setTrackNumber(uint16_t trackNum);

    // --- Getters ---
    uint32_t targetAddress() const { return m_targetAddress; }
    double latitude() const { return m_latitude; }
    double longitude() const { return m_longitude; }
    double groundSpeed() const { return m_groundSpeed; }     // knots
    double heading() const { return m_heading; }              // degrees
    double flightLevel() const { return m_flightLevel; }      // FL units
    double geometricHeight() const { return m_geoHeight; }    // feet
    double timestamp() const { return m_timestamp; }          // seconds since midnight
    uint16_t trackNumber() const { return m_trackNumber; }

private:
    uint32_t m_targetAddress = 0;     // 24-bit ICAO address
    double m_latitude = 0.0;          // degrees
    double m_longitude = 0.0;         // degrees
    double m_groundSpeed = 0.0;       // knots
    double m_heading = 0.0;           // degrees
    double m_flightLevel = 0.0;       // FL (hundreds of feet)
    double m_geoHeight = 0.0;         // feet
    double m_timestamp = 0.0;         // seconds since midnight UTC
    uint16_t m_trackNumber = 0;
};

#endif // FLIGHTDATA_H
