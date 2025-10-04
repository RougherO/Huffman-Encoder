#include <cassert>

#include "decoder.hpp"
#include "utils/utils.hpp"

namespace HuffmanEncoder {
namespace detail {
    auto readHeader(std::istream& in) -> std::expected<Header, std::error_code>
    {
        Header header;
        in.read(reinterpret_cast<char*>(&header), sizeof(Header));
        if (in.eof()) {
            return std::unexpected { std::io_errc::stream };
        }

        return header;
    }

    auto readEncodedBits(std::istream& in, Header header) -> std::expected<BitVectorType, std::error_code>
    {
        usize constexpr blockSize = BitVectorType::blockSize;

        usize encodedBitsCount     = header.compressedSize - sizeof(Header) * 8;
        usize encodedBitsRounded   = (encodedBitsCount + blockSize) & -blockSize; // next multiple of `blockSize`
        usize encodedBlocksRounded = encodedBitsRounded / blockSize;

        std::vector<BitVectorType::blockType> blocks(encodedBlocksRounded);
        in.read(reinterpret_cast<char*>(blocks.data()), encodedBlocksRounded);

        if (in.get(); !in.eof()) {
            return std::unexpected { std::io_errc::stream };
        }

        return BitVectorType { encodedBitsCount, std::move(blocks) };
    }

    auto writeDecodedBits(BitVectorType const& bv, HuffTree tree, std::ostream& out) -> std::expected<usize, std::error_code>
    {
        using BVecType = BitVectorType;

        usize constexpr blockSize = BVecType::blockSize;

        HuffTree const* curr = &tree;
        for (usize bitsRead = 0; auto block : bv.blocks()) {
            for (isize bitIndex = blockSize - 1; bitIndex >= 0;) {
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
                if (bitsRead == 1 + bv.size()) { // off-by one error
                    break;
                }
            }
        }

        if (out.bad()) {
            return std::unexpected { std::io_errc::stream };
        }

        return out.tellp(); // return bytes decompressed
    }
}

auto decodeData(std::istream& in, std::ostream& out) -> std::expected<std::pair<usize, usize>, std::error_code>
{
    auto headerReadResult = detail::readHeader(in);
    if (!headerReadResult) {
        return std::unexpected { headerReadResult.error() };
    }
    auto huffTree = createHuffTree(headerReadResult->table);

    auto readEncodedBitsResult = detail::readEncodedBits(in, *headerReadResult);
    if (!readEncodedBitsResult) {
        return std::unexpected { readEncodedBitsResult.error() };
    }

    auto encodedBitVector       = *readEncodedBitsResult;
    auto writeDecodedBitsResult = detail::writeDecodedBits(encodedBitVector, std::move(huffTree), out);
    if (!writeDecodedBitsResult) {
        return std::unexpected { writeDecodedBitsResult.error() };
    }

    return std::pair { headerReadResult->originalSize, *writeDecodedBitsResult };
}
}