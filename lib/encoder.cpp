#include "encoder.hpp"

namespace HuffmanEncoder {
namespace detail {
    auto generateFrequencyTable(std::istream& in) -> Utils::FrequencyTable
    {
        Utils::FrequencyTable freqTable {};

        char byte;
        while (in.read(&byte, sizeof(char))) {
            freqTable[static_cast<u8>(byte)]++;
        }

        return freqTable;
    }

    auto writeHeader(Header header, std::ostream& os) -> std::expected<void, std::string_view>
    {
        os.write(reinterpret_cast<char const*>(&header), sizeof(Header));
        return {};
    }
}
}