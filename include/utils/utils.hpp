#pragma once

namespace HuffmanEncoder {
namespace Utils {
    template <typename... Ts>
    struct Visitor : Ts... {
        using Ts::operator()...;
    };
}
}
