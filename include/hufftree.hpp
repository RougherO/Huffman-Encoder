#pragma once
#include <variant>
#include <memory>

#include "utils/freqtable.hpp"
#include "types.hpp"

namespace HuffmanEncoder {
struct Node;
struct Leaf;

using HuffTree = std::variant<std::unique_ptr<Node>, std::unique_ptr<Leaf>>;

struct Leaf {
    usize count {};
    u8 byte {};
};

struct Node {
    usize count {};
    HuffTree left {};
    HuffTree right {};
};

auto getCount(HuffTree const& t) -> usize;
void setCount(HuffTree& t, usize count);

auto createHuffTree(Utils::FrequencyTable freqTable) -> HuffTree;

auto operator<=>(HuffTree const& t1, HuffTree const& t2) -> std::strong_ordering;
}