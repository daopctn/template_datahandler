#ifndef SIGNALPROCESSINGCAT8CONVERTER_H
#define SIGNALPROCESSINGCAT8CONVERTER_H

#include "../core/IAsterixConverter.h"
#include "../datatypes/SignalProcessing.h"
#include "../categories/AsterixCat008.h"

/**
 * @brief Converter between AsterixCat008 (Weather Data) and SignalProcessing.
 *
 * CAT 008 weather data is mapped to SignalProcessing fields:
 *   - SAC/SIC → sensorId
 *   - Time of Day → timeOfDay
 *   - Weather intensity → detectionMode (reusing field for weather level)
 *   - Polar vector start/end range → positionX/positionY (as range pair)
 *   - Azimuth → sectorNumber
 */
class SignalProcessingCat8Converter : public IAsterixConverter<SignalProcessing, AsterixCat008>
{
public:
    SignalProcessing convert(const AsterixCat008& cat) const override;
    QByteArray encode(const SignalProcessing& data) const override;
};

#endif // SIGNALPROCESSINGCAT8CONVERTER_H
