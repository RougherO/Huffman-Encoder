#pragma once
#include <iostream>
#include <expected>

#include "header.hpp"
#include "utils/bitvector.hpp"
#include "hufftree.hpp"

namespace HuffmanEncoder {
namespace detail {
    using BitVectorType      = Utils::BitVector<u8>;
    using BitVectorTableType = Utils::BitVectorTable<BitVectorType::blockType>;

    // Generate a frequency table from the stream of data
    auto generateFrequencyTable(std::istream& in) -> Utils::FrequencyTable;
    // Generate a map of byte to the huffman code using the huffman tree
    auto generateBitVectorTable(HuffTree const tree) -> BitVectorTableType;
    // Write the header information of the compressed file
    auto writeHeader(Header const header, std::ostream& os) -> std::expected<void, std::string_view>;
    // Encode the data into bits and write the encoded data into `out`
    auto writeEncodedBits(std::istream& in, BitVectorTableType const bvTable, std::ostream& out) -> std::expected<usize, std::string_view>;
}
// Main function that runs the entire pipeline
auto encodeData(std::istream& in, std::ostream& os) -> std::expected<void, std::string_view>;
}