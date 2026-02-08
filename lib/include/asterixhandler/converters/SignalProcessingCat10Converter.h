#ifndef SIGNALPROCESSINGCAT10CONVERTER_H
#define SIGNALPROCESSINGCAT10CONVERTER_H

#include "../core/IAsterixConverter.h"
#include "../datatypes/SignalProcessing.h"
#include "../categories/AsterixCat010.h"

/**
 * @brief Converter between AsterixCat010 (SMR/Surface Movement) and SignalProcessing.
 *
 * CAT 010 uses Cartesian coordinates (X/Y in meters) instead of WGS-84.
 * This is the key difference from CAT 002 — different coordinate system.
 *
 * Mapping:
 *   - SAC/SIC → sensorId
 *   - Time of Day → timeOfDay
 *   - Position (Cartesian X/Y meters) → targetPosition
 *   - Detection mode (PSR/SSR/MLAT) → detectionMode
 *   - Message type → messageType
 */
class SignalProcessingCat10Converter : public IAsterixConverter<SignalProcessing, AsterixCat010>
{
public:
    SignalProcessing convert(const AsterixCat010& cat) const override;
    QByteArray encode(const SignalProcessing& data) const override;
};

#endif // SIGNALPROCESSINGCAT10CONVERTER_H
