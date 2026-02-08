#ifndef SIGNALPROCESSINGCAT2CONVERTER_H
#define SIGNALPROCESSINGCAT2CONVERTER_H

#include "../core/IAsterixConverter.h"
#include "../datatypes/SignalProcessing.h"
#include "../categories/AsterixCat002.h"

/**
 * @brief Converter between AsterixCat002 (Service Messages) and SignalProcessing.
 *
 * convert(): Extracts SAC/SIC, message type, sector number, time, antenna speed
 *            from CAT 002 into SignalProcessing domain object.
 *
 * encode():  Builds a CAT 002 ASTERIX data block from SignalProcessing data.
 *            Format: [CAT=2] [LEN 2 bytes] [FSPEC] [Data Items in FRN order]
 */
class SignalProcessingCat2Converter : public IAsterixConverter<SignalProcessing, AsterixCat002>
{
public:
    SignalProcessing convert(const AsterixCat002& cat) const override;
    QByteArray encode(const SignalProcessing& data) const override;
};

#endif // SIGNALPROCESSINGCAT2CONVERTER_H
