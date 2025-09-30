#pragma once
#include <bitset>

#include "utils/bitvector.hpp"

namespace HuffmanEncoder {
namespace Utils {
    template <typename BlockType>
        requires std::is_unsigned_v<BlockType>
    void BitVector<BlockType>::push(bool bit)
    {
        usize currBlockBitCount = m_bitCount % s_blockSize;
        if (currBlockBitCount == 0) {
            m_blocks.emplace_back(); // add a new bits block
        }

        m_blocks.back() |= static_cast<BlockType>(bit) << (s_blockSize - 1 - currBlockBitCount);
        m_bitCount++;
    }
    template <typename BlockType>
        requires std::is_unsigned_v<BlockType>
    void BitVector<BlockType>::push(BitVector<BlockType> bv)
    {
        usize shift = m_bitCount % s_blockSize;
        if (shift == 0) {
            m_blocks.append_range(bv.m_blocks);
            m_bitCount += bv.m_bitCount;
            return;
        }

        // estimation
        m_blocks.reserve(m_blocks.size() + bv.m_blocks.size() + 1);

        // carefully shift and add
        // new blocks
        auto carry = BlockType { 0 };
        for (auto bvBlock : bv.m_blocks) {
            m_blocks.back() |= bvBlock >> shift;
            carry            = bvBlock << (s_blockSize - shift);
            m_blocks.emplace_back(carry);
        }

        m_bitCount += bv.m_bitCount;

        // check if we have an extra dangling block
        if (usize capacity = m_blocks.size() * s_blockSize;
            (capacity - m_bitCount) >= s_blockSize) { // extra 0 block
            m_blocks.pop_back();
        }
    }

    template <typename BlockType>
        requires std::is_unsigned_v<BlockType>
    void BitVector<BlockType>::pop()
    {
        m_bitCount--;
        usize currBlockBitCount = m_bitCount % s_blockSize;
        if (currBlockBitCount == 0) {
            m_blocks.pop_back();
            return;
        }

        usize shift      = s_blockSize - currBlockBitCount;
        m_blocks.back() &= ~BlockType { 0 } << shift;
    }

    template <typename BlockType>
    auto operator<<(std::ostream& os, BitVector<BlockType> const& bvec) -> std::ostream&
    {
        constexpr usize blockSize = BitVector<BlockType>::s_blockSize;

        usize fullBlockCount = bvec.m_bitCount / blockSize;

        for (usize i = 0; i < fullBlockCount; i++) {
            os << std::bitset<blockSize> { bvec.m_blocks[i] };
        }

        usize remBitCount = bvec.m_bitCount % blockSize;

        auto lastBlock = bvec.m_blocks.back();
        for (usize shift = blockSize - 1; shift >= blockSize - remBitCount; shift--) {
            os << ((lastBlock >> shift) & 1);
        }

        return os;
    }
}
}