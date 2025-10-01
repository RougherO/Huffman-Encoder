#pragma once
#include "encoder.hpp"
#include "utils/utils.hpp"

namespace HuffmanEncoder {
namespace detail {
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
    auto writeEncodedBits(std::istream& in, Utils::BitVectorTable<BlockType> bvTable, std::ostream& out) -> std::expected<usize, std::string_view>
    {
        Utils::BitVector<BlockType> resultBitVector;

        char byte;
        while (in.read(&byte, sizeof(char))) {
            auto bv = bvTable[static_cast<u8>(byte)];
            resultBitVector.push(std::move(bv));
        }

        for (BlockType block : resultBitVector.blocks()) {
            out.write(reinterpret_cast<char const*>(&block), sizeof(BlockType));
        }

        return resultBitVector.size();
    }
}

template <typename BlockType>
auto encodeData(std::istream& in, std::ostream& out) -> std::expected<void, std::string_view>
{
    auto freqTable = detail::generateFrequencyTable(in);
    auto huffTree  = createHuffTree(freqTable);
    auto bvTable   = detail::generateBitVectorTable<BlockType>(std::move(huffTree));

    out.seekp(sizeof(Header), std::ios::beg); // skip writing header for now
    in.clear(); // clear any flags before re-reading the input
    in.seekg(0, std::ios::beg); // rewind the input stream
    auto byteEncodeResult = detail::writeEncodedBits(in, std::move(bvTable), out);
    if (!byteEncodeResult) {
        return std::unexpected { byteEncodeResult.error() };
    }

    in.clear(); // to remove any bad state and allow tellg to correctly return current position
    std::streampos inputFileSize = in.tellg(); // at this point the in has already been read to the end
    auto header                  = Header {
                         .compressedSize = *byteEncodeResult + sizeof(Header) * 8,
                         .originalSize   = inputFileSize * 8,
                         .table          = freqTable,
    };

    out.seekp(0, std::ios::beg); // rewind the output stream to write the header
    auto headerEncodeResult = detail::writeHeader(header, out);
    if (!headerEncodeResult) {
        return std::unexpected { headerEncodeResult.error() };
    }

    return {};
}
}