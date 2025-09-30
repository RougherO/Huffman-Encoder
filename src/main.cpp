#include <iostream>
#include <fstream>

#include "encoder.hpp"

// Implement writing header and writing to a file
// Implement reading header and reading from a file
// Implement decoder

int main()
{
    std::string data = "Hello World!";

    std::fstream out { "temp.huf", std::ios::binary | std::ios::out | std::ios::trunc };

    auto freqTable = HuffmanEncoder::generateFrequencyTable(data);
    auto hufTree   = HuffmanEncoder::generateHuffmanTree(freqTable);
    auto bvTable   = HuffmanEncoder::generateBitVectorTable<u8>(std::move(hufTree));

    HuffmanEncoder::encodeData(data, freqTable, bvTable, out);
}