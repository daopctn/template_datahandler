#include "TrackData.h"

TrackData::TrackData()
{
}

void TrackData::setSensorId(uint8_t sac, uint8_t sic)
{
    m_sac = sac;
    m_sic = sic;
}

void TrackData::setTimestamp(double secondsSinceMidnight)
{
    m_timestamp = secondsSinceMidnight;
}

void TrackData::setPositionWGS84(double latitude, double longitude)
{
    m_latitude = latitude;
    m_longitude = longitude;
}

void TrackData::setPositionCartesian(double xMeters, double yMeters)
{
    m_posX = xMeters;
    m_posY = yMeters;
}

void TrackData::setVelocity(double vxMs, double vyMs)
{
    m_velX = vxMs;
    m_velY = vyMs;
}

void TrackData::setAcceleration(double axMs2, double ayMs2)
{
    m_accX = axMs2;
    m_accY = ayMs2;
}

void TrackData::setTrackNumber(uint16_t trackNum)
{
    m_trackNumber = trackNum;
}

void TrackData::setMode3A(uint16_t squawk)
{
    m_mode3A = squawk;
}

void TrackData::setCallsign(const QString& callsign)
{
    m_callsign = callsign;
}

void TrackData::setMeasuredFlightLevel(double fl)
{
    m_measuredFL = fl;
}

void TrackData::setBarometricAltitude(double fl)
{
    m_baroAlt = fl;
}

void TrackData::setGeometricAltitude(double feet)
{
    m_geoAlt = feet;
}

void TrackData::setRateOfClimb(double ftPerMin)
{
    m_rateOfClimb = ftPerMin;
}
