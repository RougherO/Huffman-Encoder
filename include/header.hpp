#pragma once

#include "freqtable.hpp"
#include "types.hpp"

namespace HuffmanEncoder {
struct Header {
    usize compressedSize;
    usize originalSize;
    FrequencyTable table;
};
}