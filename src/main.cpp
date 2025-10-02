#include <fstream>

#include "decoder.hpp"
#include "encoder.hpp"

int main()
{
    std::ifstream in { "/home/roughero/Programming/Cpp/Projects/Huffman Encoder/read_orig.bin", std::ios::binary };

    std::fstream mid { "/home/roughero/Programming/Cpp/Projects/Huffman Encoder/encode.huf", std::ios::binary | std::ios::out | std::ios::in | std::ios::trunc };

    std::ofstream out { "/home/roughero/Programming/Cpp/Projects/Huffman Encoder/read_decode.bin", std::ios::binary | std::ios::trunc };

    HuffmanEncoder::encodeData(in, mid);
    mid.clear(); // clear out any bad bits
    mid.seekg(0, std::ios::beg); // reset read position
    HuffmanEncoder::decodeData(mid, out);
}