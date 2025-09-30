#include "hufftree.hpp"

namespace HuffmanEncoder {
auto getCount(HuffTree const& t) -> usize
{
    return std::visit([](auto&& node) { return node->count; }, t);
}

void setCount(HuffTree& t, usize count)
{
    return std::visit([count](auto&& node) { node->count = count; }, t);
}

auto operator<=>(HuffTree const& t1, HuffTree const& t2) -> std::strong_ordering
{
    auto t1Count = getCount(t1);
    auto t2Count = getCount(t2);

    return t1Count <=> t2Count;
}
}