#pragma once
#include <iostream>
#include <expected>

#include "header.hpp"
#include "utils/bitvector.hpp"
#include "hufftree.hpp"
#include "types.hpp"

namespace HuffmanEncoder {
namespace detail {
    // Generate a frequency table from the stream of data
    auto generateFrequencyTable(std::istream& in) -> Utils::FrequencyTable;
    // Generate a map of byte to the huffman code using the huffman tree
    template <typename BlockType>
    auto generateBitVectorTable(HuffTree tree) -> Utils::BitVectorTable<BlockType>;
    // Write the header information of the compressed file
    auto writeHeader(Header header, std::ostream& os) -> std::expected<void, std::string_view>;
    // Encode the data into bits and write the encoded data into `out`
    template <typename BlockType>
    auto writeEncodedBits(std::istream& in, Utils::BitVectorTable<BlockType> bvTable, std::ostream& out) -> std::expected<usize, std::string_view>;
}
// Main function that runs the entire pipeline
template <typename BlockType>
auto encodeData(std::istream& in, std::ostream& os) -> std::expected<void, std::string_view>;
}

#include "impl/encoder.ipp"