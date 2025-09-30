#pragma once
#include "utils/freqtable.hpp"
#include "types.hpp"

namespace HuffmanEncoder {
struct Header {
    usize compressedSize;
    usize originalSize;
    Utils::FrequencyTable table;
};
}