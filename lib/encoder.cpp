#include "encoder.hpp"
#include "utils/utils.hpp"

namespace HuffmanEncoder {
namespace detail {
    auto generateFrequencyTable(std::istream& in) -> std::expected<Utils::FrequencyTable, std::error_code>
    {
        Utils::FrequencyTable freqTable {};

        u8 byte;
        while (in.read(reinterpret_cast<char*>(&byte), sizeof(byte))) {
            freqTable[byte]++;
        }
        if (!in.eof()) {
            return std::unexpected { std::io_errc::stream };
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
        if (os.bad()) {
            return std::unexpected { std::io_errc::stream };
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
        if (!in.eof()) {
            return std::unexpected { std::io_errc::stream };
        }

        out.write(reinterpret_cast<char const*>(resultBitVector.blocks().data()), resultBitVector.blocks().size_bytes());
        if (out.bad()) {
            return std::unexpected { std::io_errc::stream };
        }

        return resultBitVector.size();
    }
}

auto encodeData(std::istream& in, std::ostream& out) -> std::expected<usize, std::error_code>
{
    auto freqTableResult = detail::generateFrequencyTable(in);
    if (!freqTableResult) {
        return std::unexpected { freqTableResult.error() };
    }

    auto huffTree = createHuffTree(*freqTableResult);

    auto bvTable   = detail::generateBitVectorTable(std::move(huffTree));

    out.seekp(sizeof(Header), std::ios::beg); // skip writing header for now
    if (!out.good()) {
        return std::unexpected { std::io_errc::stream };
    }

    in.clear(); // clear failbit flags before re-reading the input
    in.seekg(0, std::ios::beg); // rewind the input stream
    if (!in.good()) {
        return std::unexpected { std::io_errc::stream };
    }

    auto writeEncodedBitsResult = detail::writeEncodedBits(in, bvTable, out);
    if (!writeEncodedBitsResult) {
        return std::unexpected { writeEncodedBitsResult.error() };
    }

    in.clear(); // to remove any failbit and allow tellg to correctly return current position
    usize inputFileSize = static_cast<usize>(in.tellg()); // at this point the in has already been read to the end

    auto header = Header {
        .compressedSize = static_cast<usize>(*writeEncodedBitsResult + sizeof(Header) * 8),
        .originalSize   = inputFileSize,
        .table          = *freqTableResult,
    };

    out.seekp(0, std::ios::beg); // rewind the output stream to write the header
    if (!out.good()) {
        return std::unexpected { std::io_errc::stream };
    }

    auto headerEncodeResult = detail::writeHeader(header, out);
    if (!headerEncodeResult) {
        return std::unexpected { headerEncodeResult.error() };
    }

    return header.compressedSize;
}
}