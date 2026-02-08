#include "RadarData.h"

RadarData::RadarData()
{
}

void RadarData::setSensorId(uint8_t sac, uint8_t sic)
{
    m_sac = sac;
    m_sic = sic;
}

void RadarData::setTimestamp(double secondsSinceMidnight)
{
    m_timestamp = secondsSinceMidnight;
}

void RadarData::setPolarPosition(double rhoNM, double thetaDeg)
{
    m_rho = rhoNM;
    m_theta = thetaDeg;
}

void RadarData::setCartesianPosition(double xNM, double yNM)
{
    m_posX = xNM;
    m_posY = yNM;
}

void RadarData::setMode3A(uint16_t squawk)
{
    m_mode3A = squawk;
}

void RadarData::setFlightLevel(double fl)
{
    m_flightLevel = fl;
}

void RadarData::setTrackVelocity(double groundSpeedKnots, double headingDeg)
{
    m_groundSpeed = groundSpeedKnots;
    m_heading = headingDeg;
}

void RadarData::setAircraftAddress(uint32_t icaoAddress)
{
    m_aircraftAddress = icaoAddress & 0x00FFFFFF;
}

void RadarData::setTrackNumber(uint16_t trackNum)
{
    m_trackNumber = trackNum;
}
