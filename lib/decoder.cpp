#include "decoder.hpp"

namespace HuffmanEncoder {
namespace detail {
    auto readHeader(std::istream& in) -> std::expected<Header, std::string_view>
    {
        Header header;
        in.read(reinterpret_cast<char*>(&header), sizeof(Header));
        return header;
    }
}
}