#pragma once
#include <vector>
#include <algorithm>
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
        Heap(std::vector<T> elements)
            : m_elements { std::move(elements) }
        {
            std::make_heap(std::begin(m_elements), std::end(m_elements), m_comparator);
        }

        Heap(Heap const& other)            = default;
        Heap& operator=(Heap const& other) = default;

        Heap(Heap&& other) noexcept
            : m_elements { std::move(other.m_elements) }
        {
        }
        Heap& operator=(Heap&& other) noexcept
        {
            m_elements = std::move(other.m_elements);
        }

        void push(T element)
        {
            m_elements.push_back(std::move(element));
            std::push_heap(std::begin(m_elements), std::end(m_elements), m_comparator);
        }

        template <typename... Args>
        void emplace(Args&&... args)
        {
            m_elements.emplace_back(std::forward<Args>(args)...);
            std::push_heap(std::begin(m_elements), std::end(m_elements), m_comparator);
        }

        auto top() -> T const&
        {
            return m_elements.front();
        }

        auto pop() -> T
        {
            std::pop_heap(std::begin(m_elements), std::end(m_elements), m_comparator);
            auto element = std::move(m_elements.back());
            m_elements.pop_back();
            return element;
        }

        auto size() -> usize { return m_elements.size(); }
        auto empty() -> usize { return m_elements.empty(); }
    };
}
}