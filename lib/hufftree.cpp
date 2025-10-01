#include <ranges>

#include "hufftree.hpp"
#include "utils/heap.hpp"

namespace HuffmanEncoder {
auto getCount(HuffTree const& t) -> usize
{
    return std::visit([](auto&& node) { return node->count; }, t);
}

void setCount(HuffTree& t, usize count)
{
    return std::visit([count](auto&& node) { node->count = count; }, t);
}

auto createHuffTree(Utils::FrequencyTable freqTable) -> HuffTree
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

auto operator<=>(HuffTree const& t1, HuffTree const& t2) -> std::strong_ordering
{
    auto t1Count = getCount(t1);
    auto t2Count = getCount(t2);

    return t1Count <=> t2Count;
}
}