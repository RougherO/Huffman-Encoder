#pragma once
#include <algorithm>

#include "utils/heap.hpp"

namespace HuffmanEncoder {
namespace Utils {
    template <typename T, typename Comparator>
    Heap<T, Comparator>::Heap(std::vector<T> elements)
        : m_elements { std::move(elements) }
    {
        std::make_heap(std::begin(m_elements), std::end(m_elements), m_comparator);
    }

    template <typename T, typename Comparator>
    Heap<T, Comparator>::Heap(Heap&& other) noexcept
        : m_elements { std::move(other.m_elements) }
    {
    }

    template <typename T, typename Comparator>
    auto Heap<T, Comparator>::operator=(Heap&& other) noexcept -> Heap&
    {
        m_elements = std::move(other.m_elements);
        return *this;
    }

    template <typename T, typename Comparator>
    void Heap<T, Comparator>::push(T element)
    {
        m_elements.push_back(std::move(element));
        std::push_heap(std::begin(m_elements), std::end(m_elements), m_comparator);
    }

    template <typename T, typename Comparator>
    template <typename... Args>
    void Heap<T, Comparator>::emplace(Args&&... args)
    {
        m_elements.emplace_back(std::forward<Args>(args)...);
        std::push_heap(std::begin(m_elements), std::end(m_elements), m_comparator);
    }

    template <typename T, typename Comparator>
    auto Heap<T, Comparator>::pop() -> T
    {
        std::pop_heap(std::begin(m_elements), std::end(m_elements), m_comparator);
        auto element = std::move(m_elements.back());
        m_elements.pop_back();
        return element;
    }
}
}
