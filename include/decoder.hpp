#pragma once
#include <iostream>
#include <expected>

#include "header.hpp"
#include "hufftree.hpp"
#include "utils/bitvector.hpp"

namespace HuffmanEncoder {
namespace detail {
    using BitVectorType      = Utils::BitVector<u8>;
    using BitVectorTableType = Utils::BitVectorTable<BitVectorType::blockType>;

    // Read the header information of the compressed file
    auto readHeader(std::istream& in) -> std::expected<Header, std::error_code>;
    // Read the encoded data from `in` and write the decoded data into `out`
    auto readEncodedBits(std::istream& in, Header header) -> std::expected<BitVectorType, std::error_code>;
    // Decodes the encoded bit vector and writes the decoded bytes into `out`
    // Returns the bytes written in bits else error message if something goes wrong
    auto writeDecodedBits(BitVectorType const& bv, HuffTree tree, std::ostream& out) -> std::expected<usize, std::error_code>;
}
// Main function that runs the entire pipeline
auto decodeData(std::istream& in, std::ostream& out) -> std::expected<std::pair<usize, usize>, std::error_code>;
}