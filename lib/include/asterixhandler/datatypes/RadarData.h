#ifndef RADARDATA_H
#define RADARDATA_H

#include <cstdint>

/**
 * @brief Domain data type for monoradar target reports.
 *
 * Used with ASTERIX Category 048 (Monoradar Target Reports).
 *
 * Fields:
 *   - Sensor identification (SAC/SIC)
 *   - Measured position (polar: rho/theta)
 *   - Calculated position (Cartesian: X/Y)
 *   - Mode 3/A squawk code
 *   - Flight level (Mode C)
 *   - Track velocity (ground speed + heading)
 *   - Aircraft address (ICAO 24-bit)
 *   - Track number
 *   - Timestamp
 */
class RadarData
{
public:
    RadarData();

    // --- Setters ---
    void setSensorId(uint8_t sac, uint8_t sic);
    void setTimestamp(double secondsSinceMidnight);
    void setPolarPosition(double rhoNM, double thetaDeg);
    void setCartesianPosition(double xNM, double yNM);
    void setMode3A(uint16_t squawk);
    void setFlightLevel(double fl);
    void setTrackVelocity(double groundSpeedKnots, double headingDeg);
    void setAircraftAddress(uint32_t icaoAddress);
    void setTrackNumber(uint16_t trackNum);

    // --- Getters ---
    uint8_t sac() const { return m_sac; }
    uint8_t sic() const { return m_sic; }
    double timestamp() const { return m_timestamp; }
    double rho() const { return m_rho; }              // NM
    double theta() const { return m_theta; }           // degrees
    double positionX() const { return m_posX; }        // NM
    double positionY() const { return m_posY; }        // NM
    uint16_t mode3A() const { return m_mode3A; }
    double flightLevel() const { return m_flightLevel; }
    double groundSpeed() const { return m_groundSpeed; }  // knots
    double heading() const { return m_heading; }          // degrees
    uint32_t aircraftAddress() const { return m_aircraftAddress; }
    uint16_t trackNumber() const { return m_trackNumber; }

private:
    uint8_t m_sac = 0;
    uint8_t m_sic = 0;
    double m_timestamp = 0.0;
    double m_rho = 0.0;
    double m_theta = 0.0;
    double m_posX = 0.0;
    double m_posY = 0.0;
    uint16_t m_mode3A = 0;
    double m_flightLevel = 0.0;
    double m_groundSpeed = 0.0;
    double m_heading = 0.0;
    uint32_t m_aircraftAddress = 0;
    uint16_t m_trackNumber = 0;
};

#endif // RADARDATA_H
