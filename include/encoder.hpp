#pragma once
#include <iostream>
#include <expected>
#include <system_error>

#include "header.hpp"
#include "utils/bitvector.hpp"
#include "hufftree.hpp"

namespace HuffmanEncoder {
namespace detail {
    using BitVectorType      = Utils::BitVector<u8>;
    using BitVectorTableType = Utils::BitVectorTable<BitVectorType::blockType>;

    // Generate a frequency table from the stream of data
    auto generateFrequencyTable(std::istream& in) -> std::expected<Utils::FrequencyTable, std::error_code>;
    // Generate a map of byte to the huffman code using the huffman tree
    auto generateBitVectorTable(HuffTree tree) -> BitVectorTableType;
    // Write the header information of the compressed file
    auto writeHeader(Header header, std::ostream& os) -> std::expected<void, std::error_code>;
    // Encode the data into bits and write the encoded data into `out`
    // Return in bit count how many bits were encoded
    auto writeEncodedBits(std::istream& in, BitVectorTableType const& bvTable, std::ostream& out) -> std::expected<usize, std::error_code>;
}
// Main function that runs the entire pipeline
// On success returns the total bytes of the compressed file
// On error returns the error code
auto encodeData(std::istream& in, std::ostream& os) -> std::expected<usize, std::error_code>;
}