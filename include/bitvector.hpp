#pragma once
#include <ostream>
#include <vector>
#include <bitset>

#include "types.hpp"

namespace HuffmanEncoder {
namespace Utils {
    template <typename BlockType>
        requires std::is_unsigned_v<BlockType>
    class BitVector {
        static constexpr usize s_blockSize = sizeof(BlockType) * 8;

        std::vector<BlockType> m_blocks;
        usize m_bitCount {};

    public:
        void push(bool bit)
        {
            usize currBlockBitCount = m_bitCount % s_blockSize;
            if (currBlockBitCount == 0) {
                m_blocks.emplace_back(); // add a new bits block
            }

            m_blocks.back() |= static_cast<BlockType>(bit) << (s_blockSize - 1 - currBlockBitCount);
            m_bitCount++;
        }

        void push(BitVector<BlockType> bv)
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

        void pop()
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

        auto blocks() const noexcept -> std::vector<BlockType> const& { return m_blocks; }
        auto empty() const noexcept -> bool { return m_bitCount == 0; }
        auto size() const noexcept -> usize { return m_bitCount; }

        // Returns whether the bitvector is completely
        // filled without any trailing zeroes
        auto filled() const noexcept -> bool { return m_bitCount % s_blockSize == 0; }

        friend auto operator<<(std::ostream& os, BitVector const& bvec) -> std::ostream&
        {
            usize fullBlockCount = bvec.m_bitCount / s_blockSize;

            for (usize i = 0; i < fullBlockCount; i++) {
                os << std::bitset<s_blockSize> { bvec.m_blocks[i] };
            }

            usize remBitCount = bvec.m_bitCount % s_blockSize;

            auto lastBlock = bvec.m_blocks.back();
            for (usize shift = s_blockSize - 1; shift >= s_blockSize - remBitCount; shift--) {
                os << ((lastBlock >> shift) & 1);
            }

            return os;
        }
    };

    template <typename BlockType>
    using BitVectorTable = std::array<Utils::BitVector<BlockType>, 256>;
}
}