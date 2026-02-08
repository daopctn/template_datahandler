#ifndef IASTERIXCONVERTER_H
#define IASTERIXCONVERTER_H

#include <QByteArray>

/**
 * @brief Interface for converting between ASTERIX category objects and domain data types.
 *
 * @tparam TData   The domain data type (e.g., RadarData, FlightData)
 * @tparam TCat    The ASTERIX category parser type (e.g., AsterixCat048)
 *
 * Usage:
 *   - convert(): Decodes an ASTERIX category object into a domain data type
 *   - encode():  Encodes a domain data type back into raw ASTERIX bytes
 */
template <typename TData, typename TCat>
class IAsterixConverter
{
public:
    virtual ~IAsterixConverter() = default;

    /**
     * @brief Convert (decode) from ASTERIX category object to domain data type.
     * @param cat  Parsed ASTERIX category object
     * @return     Domain data object populated from the category fields
     */
    virtual TData convert(const TCat& cat) const = 0;

    /**
     * @brief Encode domain data type back to raw ASTERIX bytes.
     * @param data  Domain data object
     * @return      Raw ASTERIX bytes (CAT + LEN + FSPEC + data items)
     */
    virtual QByteArray encode(const TData& data) const = 0;
};

#endif // IASTERIXCONVERTER_H
