#pragma once
#include <vector>
#include <functional>

#include "types.hpp"

namespace HuffmanEncoder {
namespace Utils {
    template <typename T, typename Comparator = std::less<T>>
    class Heap {
        std::vector<T> m_elements;
        Comparator m_comparator;

    public:
        Heap() = default;
        Heap(std::vector<T> elements);

        Heap(Heap const& other)            = default;
        Heap& operator=(Heap const& other) = default;

        Heap(Heap&& other) noexcept;
        Heap& operator=(Heap&& other) noexcept;

        void push(T element);

        template <typename... Args>
        void emplace(Args&&... args);

        auto top() const noexcept -> T const& { return m_elements.front(); }

        auto pop() -> T;

        auto size() const noexcept -> usize { return m_elements.size(); }

        auto empty() const noexcept -> usize { return m_elements.empty(); }
    };
}
}

#include "impl/heap.ipp"