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
    auto readHeader(std::istream& in) -> std::expected<Header, std::string_view>;
    // Read the encoded data from `in` and write the decoded data into `out`
    auto readEncodedBits(std::istream& in, Header const header) -> std::expected<BitVectorType, std::string_view>;
    // Decodes the encoded bit vector and writes the decoded bytes into `out`
    // Returns the bytes written in bits else error message if something goes wrong
    auto writeDecodedBits(BitVectorType const bv, HuffTree const tree, std::ostream& out) -> std::expected<usize, std::string_view>;
}
// Main function that runs the entire pipeline
auto decodeData(std::istream& in, std::ostream& out) -> std::expected<usize, std::string_view>;
}