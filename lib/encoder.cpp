#include "encoder.hpp"
#include "utils/utils.hpp"

namespace HuffmanEncoder {
namespace detail {
    auto generateFrequencyTable(std::istream& in) -> Utils::FrequencyTable
    {
        Utils::FrequencyTable freqTable {};

        char byte;
        while (in.read(&byte, sizeof(char))) {
            freqTable[static_cast<u8>(byte)]++;
        }

        return freqTable;
    }

    auto generateBitVectorTable(HuffTree const tree) -> BitVectorTableType
    {
        BitVectorTableType bvTable;
        BitVectorType currBitPrefix;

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

    auto writeHeader(Header const header, std::ostream& os) -> std::expected<void, std::string_view>
    {
        os.write(reinterpret_cast<char const*>(&header), sizeof(Header));
        return {};
    }

    auto writeEncodedBits(std::istream& in, BitVectorTableType const bvTable, std::ostream& out) -> std::expected<usize, std::string_view>
    {
        BitVectorType resultBitVector;

        char byte;
        while (in.read(&byte, sizeof(char))) {
            auto bv = bvTable[static_cast<u8>(byte)];
            resultBitVector.push(std::move(bv));
        }

        for (auto block : resultBitVector.blocks()) {
            out.write(reinterpret_cast<char const*>(&block), sizeof(block));
        }

        return resultBitVector.size();
    }
}

auto encodeData(std::istream& in, std::ostream& out) -> std::expected<void, std::string_view>
{
    auto freqTable = detail::generateFrequencyTable(in);
    auto huffTree  = createHuffTree(freqTable);
    auto bvTable   = detail::generateBitVectorTable(std::move(huffTree));

    out.seekp(sizeof(Header), std::ios::beg); // skip writing header for now
    in.clear(); // clear any flags before re-reading the input
    in.seekg(0, std::ios::beg); // rewind the input stream
    auto bitsEncodeResult = detail::writeEncodedBits(in, std::move(bvTable), out);
    if (!bitsEncodeResult) {
        return std::unexpected { bitsEncodeResult.error() };
    }

    in.clear(); // to remove any bad state and allow tellg to correctly return current position
    std::streampos inputFileSize = in.tellg(); // at this point the in has already been read to the end
    auto header                  = Header {
                         .compressedSize = *bitsEncodeResult + sizeof(Header) * 8,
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