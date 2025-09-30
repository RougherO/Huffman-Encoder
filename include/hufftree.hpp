#pragma once
#include <variant>
#include <memory>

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

auto getCount(HuffTree const& t) -> usize
{
    return std::visit([](auto&& node) { return node->count; }, t);
}

void setCount(HuffTree& t, usize count)
{
    return std::visit([count](auto&& node) { node->count = count; }, t);
}

auto operator<=>(HuffTree const& t1, HuffTree const& t2)
{
    auto t1Count = getCount(t1);
    auto t2Count = getCount(t2);

    return t1Count <=> t2Count;
}
}