#ifndef GENERICASTERIXUNPACKER_H
#define GENERICASTERIXUNPACKER_H

#include <QByteArray>

/**
 * @brief Generic unpacker that converts raw ASTERIX record data into a category object.
 *
 * @tparam TCat  The ASTERIX category type (e.g., AsterixCat048).
 *               Must have a static parse(const QByteArray&) method.
 *
 * Usage:
 *   GenericAsterixUnpacker<AsterixCat048> unpacker;
 *   AsterixCat048 cat = unpacker.unpack(recordData);
 *
 * The unpacker simply delegates to TCat::parse(). This indirection allows
 * GenericDataHandler to work with any category through a uniform interface.
 */
template <typename TCat>
class GenericAsterixUnpacker
{
public:
    /**
     * @brief Unpack raw record data into a category object.
     * @param recordData  Raw record bytes (FSPEC + data items, without CAT+LEN)
     * @return Parsed category object
     */
    TCat unpack(const QByteArray& recordData) const
    {
        return TCat::parse(recordData);
    }

    /**
     * @brief Returns the expected ASTERIX category number.
     *
     * Creates a temporary instance to query the category number.
     * Used by GenericDataHandler to filter incoming data blocks.
     */
    int expectedCategory() const
    {
        TCat temp;
        return temp.getCategoryNumber();
    }
};

#endif // GENERICASTERIXUNPACKER_H
