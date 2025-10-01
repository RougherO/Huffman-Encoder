#pragma once
#include "decoder.hpp"
#include "hufftree.hpp"
#include "utils/utils.hpp"

namespace HuffmanEncoder {
namespace detail {
    template <typename BlockType>
    auto readEncodedBits(std::istream& in, Header header) -> std::expected<Utils::BitVector<BlockType>, std::string_view>
    {
        header.compressedSize -= sizeof(Header) * 8;

        usize constexpr blockSize = Utils::BitVector<BlockType>::blockSize;
        usize encodedBits         = (header.compressedSize + blockSize) & -blockSize;
        usize encodedBlocks       = encodedBits / blockSize;

        std::vector<BlockType> blocks(encodedBlocks);
        in.read(reinterpret_cast<char*>(blocks.data()), encodedBlocks * sizeof(BlockType));

        auto bvec = Utils::BitVector<BlockType> { header.compressedSize, std::move(blocks) };

        return bvec;
    }

    template <typename BlockType>
    auto writeDecodedBits(Utils::BitVector<BlockType> bvec, HuffTree tree, std::ostream& out) -> std::expected<usize, std::string_view>
    {
        HuffTree const* curr = &tree;

        usize bitsRead = 0;
        for (BlockType block : bvec.blocks()) {
            for (int bitIndex = sizeof(BlockType) * 8 - 1; bitIndex >= 0;) {
                std::visit(Utils::Visitor {
                               [&](std::unique_ptr<Node> const& internal) {
                                   curr = std::array { &internal->left, &internal->right }[(block >> bitIndex) & 1];
                                   bitIndex--;
                                   bitsRead++;
                               },
                               [&](std::unique_ptr<Leaf> const& leaf) {
                                   out.write(reinterpret_cast<char const*>(&leaf->byte), sizeof(char));
                                   curr = &tree;
                               },
                           },
                           *curr);
                if (bitsRead == 1 + bvec.size()) { // off-by one error
                    break;
                }
            }
        }

        out.clear(); // clear any error bits
        return out.tellp() * 8; // return bits decompressed
    }
}

template <typename BlockType>
auto decodeData(std::istream& in, std::ostream& out) -> std::expected<usize, std::string_view>
{
    auto headerReadResult = detail::readHeader(in);
    if (!headerReadResult) {
        return std::unexpected { headerReadResult.error() };
    }
    auto huffTree = createHuffTree(headerReadResult->table);

    auto encodedBitVectorReadResult = detail::readEncodedBits<BlockType>(in, std::move(*headerReadResult));
    if (!encodedBitVectorReadResult) {
        return std::unexpected { encodedBitVectorReadResult.error() };
    }

    auto encodedBitVector       = *encodedBitVectorReadResult;
    auto writeDecodedBitsResult = detail::writeDecodedBits(std::move(encodedBitVector), std::move(huffTree), out);

    return writeDecodedBitsResult;
}
}