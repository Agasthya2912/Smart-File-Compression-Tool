/*  compressor.cpp
 *  Reads a text/binary file, builds a Huffman tree, encodes the content,
 *  and writes a .huff compressed file with the following layout:
 *
 *  ┌─────────────────────────────────────────────────────┐
 *  │  [4 bytes]  tree-serialisation length (big-endian)  │
 *  │  [N bytes]  tree serialisation string               │
 *  │  [4 bytes]  original text length (big-endian)       │
 *  │  [1 byte]   padding bit count (0-7)                 │
 *  │  [M bytes]  packed bit-stream                       │
 *  └─────────────────────────────────────────────────────┘
 */

#include "huffman.h"
#include "utils.h"
#include <iostream>
#include <iomanip>
#include <vector>
#include <stdexcept>

// Helper: write a 32-bit unsigned int in big-endian
static void writeUint32(std::vector<unsigned char>& buf, uint32_t val) {
    buf.push_back((val >> 24) & 0xFF);
    buf.push_back((val >> 16) & 0xFF);
    buf.push_back((val >>  8) & 0xFF);
    buf.push_back((val      ) & 0xFF);
}

void compress(const std::string& inputPath, const std::string& outputPath) {
    std::cout << "─── Compressing: " << inputPath << " → " << outputPath << "\n";

    // 1. Read input
    std::string text = utils::readTextFile(inputPath);
    if (text.empty()) throw std::runtime_error("Input file is empty.");

    // 2. Frequency map
    auto freqMap = utils::buildFrequencyMap(text);
    std::cout << "Unique characters : " << freqMap.size() << "\n";

    // 3. Build Huffman tree
    HuffmanTree tree;
    tree.build(freqMap);

    // 4. Generate codes
    std::unordered_map<char, std::string> codes;
    tree.generateCodes(codes);

    // 5. Encode text → bit-string
    std::string bitStream;
    bitStream.reserve(text.size() * 4);   // rough estimate
    for (char c : text) bitStream += codes.at(c);

    // 6. Pack bits → bytes
    int padding = 0;
    auto packedBits = utils::bitStringToBytes(bitStream, padding);

    // 7. Serialise tree
    std::string treeSer = tree.serialise();

    // 8. Assemble file payload
    std::vector<unsigned char> fileData;
    writeUint32(fileData, static_cast<uint32_t>(treeSer.size()));
    for (char c : treeSer) fileData.push_back(static_cast<unsigned char>(c));
    writeUint32(fileData, static_cast<uint32_t>(text.size()));
    fileData.push_back(static_cast<unsigned char>(padding));
    fileData.insert(fileData.end(), packedBits.begin(), packedBits.end());

    // 9. Write output
    utils::writeBinaryFile(outputPath, fileData);

    // 10. Print stats
    auto stats = utils::computeStats(text.size(), fileData.size());
    utils::printStats(stats);

    // 11. Show Huffman codes table
    std::cout << "Huffman Code Table:\n";
    std::cout << std::string(40, '-') << "\n";
    std::cout << "  Char   |  Freq  |  Code\n";
    std::cout << std::string(40, '-') << "\n";
    for (auto& [ch, code] : codes) {
        char display = (ch == '\n') ? 'N' : (ch == ' ') ? '_' : (ch == '\t') ? 'T' : ch;
        std::cout << "   '" << display << "'    |  "
                  << std::setw(4) << freqMap.at(ch) << "  |  " << code << "\n";
    }
    std::cout << std::string(40, '-') << "\n";
}
