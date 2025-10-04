#pragma once

namespace HuffmanEncoder {
namespace Utils {
    template <typename... Ts>
    struct Visitor : Ts... {
        using Ts::operator()...;
    };
}
}

#define MAKE_ERRC() std::make_error_code(std::errc { errno })
