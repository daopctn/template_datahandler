#include "FlightData.h"

FlightData::FlightData()
{
}

void FlightData::setTargetAddress(uint32_t icaoAddress)
{
    m_targetAddress = icaoAddress & 0x00FFFFFF;  // Mask to 24 bits
}

void FlightData::setPosition(double latitude, double longitude)
{
    m_latitude = latitude;
    m_longitude = longitude;
}

void FlightData::setVelocity(double groundSpeedKnots, double headingDegrees)
{
    m_groundSpeed = groundSpeedKnots;
    m_heading = headingDegrees;
}

void FlightData::setFlightLevel(double fl)
{
    m_flightLevel = fl;
}

void FlightData::setGeometricHeight(double feet)
{
    m_geoHeight = feet;
}

void FlightData::setTimestamp(double secondsSinceMidnight)
{
    m_timestamp = secondsSinceMidnight;
}

void FlightData::setTrackNumber(uint16_t trackNum)
{
    m_trackNumber = trackNum;
}
