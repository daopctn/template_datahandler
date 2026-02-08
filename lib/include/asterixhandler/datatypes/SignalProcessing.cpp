#include "SignalProcessing.h"

SignalProcessing::SignalProcessing()
{
}

void SignalProcessing::setSensorId(uint8_t sac, uint8_t sic)
{
    m_sac = sac;
    m_sic = sic;
}

void SignalProcessing::setTimeOfDay(double seconds)
{
    m_timeOfDay = seconds;
}

void SignalProcessing::setAntennaSpeed(double secondsPerRevolution)
{
    m_antennaSpeed = secondsPerRevolution;
}

void SignalProcessing::setSectorNumber(double degrees)
{
    m_sectorNumber = degrees;
}

void SignalProcessing::setMessageType(uint8_t type)
{
    m_messageType = type;
}

void SignalProcessing::setTargetPosition(double x, double y)
{
    m_posX = x;
    m_posY = y;
}

void SignalProcessing::setTargetSize(double length, double width)
{
    m_targetLength = length;
    m_targetWidth = width;
}

void SignalProcessing::setDetectionMode(uint8_t mode)
{
    m_detectionMode = mode;
}
