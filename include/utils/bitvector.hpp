#pragma once
#include <ostream>
#include <vector>

#include "types.hpp"

namespace HuffmanEncoder {
namespace Utils {
    template <typename BlockType>
        requires std::is_unsigned_v<BlockType>
    class BitVector {
        usize m_bitCount {};
        std::vector<BlockType> m_blocks;

    public:
        using blockType = BlockType;

        static constexpr usize blockSize = sizeof(BlockType) * 8;

        BitVector() = default;
        BitVector(usize bitCount, std::vector<BlockType> blocks)
            : m_bitCount { bitCount }
            , m_blocks { std::move(blocks) }
        {
        }

        // push a new bit to the end
        void push(bool bit);
        // push a new bitvector to the end
        void push(BitVector<BlockType> bv);
        // pop the last bit
        void pop();
        // returns `BlockType` sized span of bytes
        auto blocks() const noexcept -> std::span<BlockType const> { return m_blocks; }
        auto empty() const noexcept -> bool { return m_bitCount == 0; }
        // number of bits
        auto size() const noexcept -> usize { return m_bitCount; }
        // Returns whether the bitvector is completely
        // filled without any trailing zeroes
        auto filled() const noexcept -> bool { return m_bitCount % blockSize == 0; }

        template <typename U>
        friend auto operator<<(std::ostream& os, BitVector<U> const& bvec) -> std::ostream&;
    };

    template <typename BlockType>
    using BitVectorTable = std::array<Utils::BitVector<BlockType>, 256>;
}
}

#include "impl/bitvector.ipp"