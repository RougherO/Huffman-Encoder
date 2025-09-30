#pragma once
#include "encoder.hpp"
#include "utils/utils.hpp"

namespace HuffmanEncoder {
template <typename BlockType>
auto generateBitVectorTable(HuffTree tree) -> Utils::BitVectorTable<BlockType>
{
    Utils::BitVectorTable<BlockType> bvTable;
    Utils::BitVector<BlockType> currBitPrefix;

    std::visit(Utils::Visitor {
                   [&]<typename Self>(this Self&& self, std::unique_ptr<Node> const& internal) -> void {
                       // append 0 to prefix for left node
                       currBitPrefix.push(0);
                       std::visit(std::forward<Self>(self), internal->left);
                       currBitPrefix.pop();

                       // append 1 to prefix for right node
                       currBitPrefix.push(1);
                       std::visit(std::forward<Self>(self), internal->right);
                       currBitPrefix.pop();
                   },
                   [&](std::unique_ptr<Leaf> const& leaf) {
                       bvTable[leaf->byte] = currBitPrefix;
                   },
               },
               tree);

    return bvTable;
}

template <typename BlockType>
auto writeEncodedBytes(Utils::BitVectorTable<BlockType> bvTable, std::span<char> bytes, std::ostream& os) -> std::expected<usize, std::string_view>
{
    Utils::BitVector<BlockType> resultBitVector;
    for (char byte : bytes) {
        auto bv = bvTable[static_cast<u8>(byte)];
        resultBitVector.push(std::move(bv));
    }

    for (BlockType block : resultBitVector.blocks()) {
        os.write(reinterpret_cast<char const*>(&block), sizeof(BlockType));
    }

    return resultBitVector.size();
}

template <typename BlockType>
auto encodeData(std::span<char> data, Utils::FrequencyTable freqTable, Utils::BitVectorTable<BlockType> bvTable, std::ostream& os) -> std::expected<void, std::string_view>
{
    os.seekp(sizeof(Header), std::ios::beg);

    auto byteEncodeResult = writeEncodedBytes(std::move(bvTable), data, os);
    if (!byteEncodeResult) {
        return std::unexpected { byteEncodeResult.error() };
    }

    os.seekp(0, std::ios::beg);
    auto header = Header {
        .compressedSize = byteEncodeResult.value(),
        .originalSize   = data.size() * 8,
        .table          = freqTable,
    };

    auto headerEncodeResult = writeHeader(header, os);
    if (!headerEncodeResult) {
        return std::unexpected { headerEncodeResult.error() };
    }

    return {};
}
}