#include "decoder.hpp"
#include "utils/utils.hpp"

namespace HuffmanEncoder {
namespace detail {
    auto readHeader(std::istream& in) -> std::expected<Header, std::string_view>
    {
        Header header;
        in.read(reinterpret_cast<char*>(&header), sizeof(Header));
        return header;
    }

    auto readEncodedBits(std::istream& in, Header const header) -> std::expected<BitVectorType, std::string_view>
    {
        usize constexpr blockSize = BitVectorType::blockSize;

        usize const encodedBitsCount     = header.compressedSize - sizeof(Header) * 8;
        usize const encodedBitsRounded   = (encodedBitsCount + blockSize) & -blockSize; // next multiple of `blockSize`
        usize const encodedBlocksRounded = encodedBitsRounded / blockSize;

        std::vector<BitVectorType::blockType> blocks(encodedBlocksRounded);
        in.read(reinterpret_cast<char*>(blocks.data()), std::ssize(blocks));

        return BitVectorType { encodedBitsCount, std::move(blocks) };
    }

    auto writeDecodedBits(BitVectorType const bv, HuffTree const tree, std::ostream& out) -> std::expected<usize, std::string_view> // NOLINT(performance-unnecessary-value-param)
    {
        using BVecType = BitVectorType;

        usize constexpr blockSize = BVecType::blockSize;

        HuffTree const* curr = &tree;
        for (usize bitsRead = 0; auto block : bv.blocks()) {
            for (int bitIndex = blockSize - 1; bitIndex >= 0;) {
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

        out.clear(); // clear any error bits
        return out.tellp() * 8; // return bits decompressed
    }
}

auto decodeData(std::istream& in, std::ostream& out) -> std::expected<usize, std::string_view>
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
    auto writeDecodedBitsResult = detail::writeDecodedBits(std::move(encodedBitVector), std::move(huffTree), out);

    return writeDecodedBitsResult;
}
}