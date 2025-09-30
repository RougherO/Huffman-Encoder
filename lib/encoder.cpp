#include <ranges>

#include "encoder.hpp"
#include "utils/heap.hpp"

namespace HuffmanEncoder {
auto generateFrequencyTable(std::span<char> bytes) -> Utils::FrequencyTable
{
    Utils::FrequencyTable freqTable {};

    for (char byte : bytes) {
        freqTable[static_cast<u8>(byte)]++;
    }

    return freqTable;
}

auto generateHuffmanTree(Utils::FrequencyTable freqTable) -> HuffTree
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

auto writeHeader(Header header, std::ostream& os) -> std::expected<void, std::string_view>
{
    os.write(reinterpret_cast<char const*>(&header), sizeof(Header));
    return {};
}
}