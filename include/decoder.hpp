#pragma once
#include <iostream>
#include <expected>

#include "header.hpp"
#include "hufftree.hpp"
#include "utils/bitvector.hpp"

namespace HuffmanEncoder {
namespace detail {
    // Read the header information of the compressed file
    auto readHeader(std::istream& in) -> std::expected<Header, std::string_view>;
    // Read the encoded data from `in` and write the decoded data into `out`
    template <typename BlockType>
    auto readEncodedBits(std::istream& in, Header header) -> std::expected<Utils::BitVector<BlockType>, std::string_view>;
    // Decodes the encoded bit vector and writes the decoded bytes into `out`
    // Returns the bytes written in bits else error message if something goes wrong
    template <typename BlockType>
    auto writeDecodedBits(Utils::BitVector<BlockType> bvec, HuffTree tree, std::ostream& out) -> std::expected<usize, std::string_view>;
}
// Main function that runs the entire pipeline
template <typename BlockType>
auto decodeData(std::istream& in, std::ostream& out) -> std::expected<usize, std::string_view>;
}

#include "impl/decoder.ipp"