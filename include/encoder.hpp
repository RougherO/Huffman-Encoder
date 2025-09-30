#pragma once
#include <functional>
#include <ranges>
#include <ostream>
#include <expected>

#include "header.hpp"
#include "freqtable.hpp"
#include "bitvector.hpp"
#include "heap.hpp"
#include "hufftree.hpp"
#include "types.hpp"
#include "utils.hpp"

namespace HuffmanEncoder {
auto generateFrequencyTable(std::span<char> bytes) -> FrequencyTable
{
    FrequencyTable freqTable {};

    for (char byte : bytes) {
        freqTable[static_cast<u8>(byte)]++;
    }

    return freqTable;
}

auto generateHuffmanTree(FrequencyTable freqTable) -> HuffTree
{
    Utils::Heap<HuffTree, std::greater<>> heap;

    for (auto [byte, freq] : freqTable | std::views::enumerate) {
        // skip bytes which are not present
        if (freq == 0) {
            continue;
        }
        // initially all will be leaf nodes with
        // corresponding byte and their frequencies
        heap.emplace(std::make_unique<Leaf>(Leaf {
            .count = freq,
            .byte  = static_cast<u8>(byte),
        }));
    }

    while (heap.size() != 1) {
        // pop out minimum two frequency
        // sub trees and combine them
        auto first  = heap.pop();
        auto second = heap.pop();

        auto fCount = getCount(first);
        auto sCount = getCount(second);

        auto node = std::make_unique<Node>(Node {
            fCount + sCount,
            std::move(first),
            std::move(second),
        });

        heap.emplace(std::move(node));
    }

    return heap.pop();
}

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

auto writeHeader(Header header, std::ostream& os) -> std::expected<void, std::string_view>
{
    os.write(reinterpret_cast<char const*>(&header), sizeof(Header));
    return {};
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
auto encodeData(std::span<char> data, FrequencyTable freqTable, Utils::BitVectorTable<BlockType> bvTable, std::ostream& os) -> std::expected<void, std::string_view>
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