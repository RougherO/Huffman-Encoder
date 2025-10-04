#include "encoder.hpp"
#include "utils/utils.hpp"

namespace HuffmanEncoder {
namespace detail {
    auto generateFrequencyTable(std::istream& in) -> Utils::FrequencyTable
    {
        Utils::FrequencyTable freqTable {};

        u8 byte;
        while (in.read(reinterpret_cast<char*>(&byte), sizeof(byte))) {
            freqTable[byte]++;
        }

        return freqTable;
    }

    auto generateBitVectorTable(HuffTree tree) -> BitVectorTableType
    {
        BitVectorTableType bvTable;
        BitVectorType currBitPrefix;

        std::visit(Utils::Visitor {
                       [&](this auto const& self, std::unique_ptr<Node> const& internal) -> void {
                           // append 0 to prefix for left node
                           currBitPrefix.push(0);
                           std::visit(self, internal->left);
                           currBitPrefix.pop();

                           // append 1 to prefix for right node
                           currBitPrefix.push(1);
                           std::visit(self, internal->right);
                           currBitPrefix.pop();
                       },
                       [&](std::unique_ptr<Leaf> const& leaf) -> void {
                           bvTable[leaf->byte] = currBitPrefix;
                       },
                   },
                   tree);

        return bvTable;
    }

    auto writeHeader(Header header, std::ostream& os) -> std::expected<void, std::error_code>
    {
        os.write(reinterpret_cast<char const*>(&header), sizeof(Header));
        if (!os.good()) {
            return std::unexpected { MAKE_ERRC() };
        }

        return {};
    }

    auto writeEncodedBits(std::istream& in, BitVectorTableType const& bvTable, std::ostream& out) -> std::expected<usize, std::error_code>
    {
        BitVectorType resultBitVector;

        u8 byte;
        while (in.read(reinterpret_cast<char*>(&byte), sizeof(byte))) {
            resultBitVector.push(bvTable[byte]);
        }

        out.write(reinterpret_cast<char const*>(resultBitVector.blocks().data()), resultBitVector.blocks().size_bytes());
        if (!out.good()) {
            std::unexpected { MAKE_ERRC() };
        }

        return resultBitVector.size();
    }
}

auto encodeData(std::istream& in, std::ostream& out) -> std::expected<usize, std::error_code>
{
    auto freqTable = detail::generateFrequencyTable(in);
    auto huffTree  = createHuffTree(freqTable);
    auto bvTable   = detail::generateBitVectorTable(std::move(huffTree));

    out.seekp(sizeof(Header), std::ios::beg); // skip writing header for now
    if (!out.good()) {
        return std::unexpected { MAKE_ERRC() };
    }

    in.clear(); // clear any flags before re-reading the input
    in.seekg(0, std::ios::beg); // rewind the input stream
    if (!in.good()) {
        return std::unexpected { MAKE_ERRC() };
    }

    auto bitsEncodeResult = detail::writeEncodedBits(in, bvTable, out);
    if (!bitsEncodeResult) {
        return std::unexpected { bitsEncodeResult.error() };
    }

    in.clear(); // to remove any bad state and allow tellg to correctly return current position
    std::streampos inputFileSize = in.tellg(); // at this point the in has already been read to the end
    if (inputFileSize == -1) {
        return std::unexpected { MAKE_ERRC() };
    }

    auto header = Header {
        .compressedSize = *bitsEncodeResult + sizeof(Header) * 8,
        .originalSize   = static_cast<usize>(inputFileSize),
        .table          = freqTable,
    };

    out.seekp(0, std::ios::beg); // rewind the output stream to write the header
    if (!out.good()) {
        return std::unexpected { MAKE_ERRC() };
    }

    auto headerEncodeResult = detail::writeHeader(header, out);
    if (!headerEncodeResult) {
        return std::unexpected { headerEncodeResult.error() };
    }

    return header.compressedSize / 8;
}
}