/*  decompressor.cpp
 *  Reads a .huff file, reconstructs the Huffman tree from metadata,
 *  decodes the bit-stream, and writes the recovered original file.
 */

#include "huffman.h"
#include "utils.h"
#include <iostream>
#include <vector>
#include <stdexcept>

// Helper: read a 32-bit unsigned int in big-endian from a byte buffer
static uint32_t readUint32(const std::vector<unsigned char>& buf, size_t& pos) {
    if (pos + 4 > buf.size()) throw std::runtime_error("Unexpected end of compressed file.");
    uint32_t val = (static_cast<uint32_t>(buf[pos])   << 24) |
                   (static_cast<uint32_t>(buf[pos+1]) << 16) |
                   (static_cast<uint32_t>(buf[pos+2]) <<  8) |
                   (static_cast<uint32_t>(buf[pos+3]));
    pos += 4;
    return val;
}

void decompress(const std::string& inputPath, const std::string& outputPath) {
    std::cout << "─── Decompressing: " << inputPath << " → " << outputPath << "\n";

    // 1. Read compressed file
    auto fileData = utils::readBinaryFile(inputPath);
    size_t pos = 0;

    // 2. Parse tree serialisation
    uint32_t treeLen = readUint32(fileData, pos);
    std::string treeSer(reinterpret_cast<const char*>(&fileData[pos]), treeLen);
    pos += treeLen;

    // 3. Parse original text length & padding
    uint32_t originalLen = readUint32(fileData, pos);
    int paddingBits = static_cast<int>(fileData[pos++]);

    // 4. Extract packed bytes
    std::vector<unsigned char> packedBytes(fileData.begin() + pos, fileData.end());

    // 5. Rebuild tree
    HuffmanTree tree;
    tree.deserialise(treeSer);

    // 6. Unpack bytes → bit-string
    std::string bitStream = utils::bytesToBitString(packedBytes, paddingBits);

    // 7. Decode bit-stream
    std::string recovered = tree.decode(bitStream);

    // Safety check
    if (recovered.size() != originalLen) {
        std::cerr << "[WARNING] Recovered length (" << recovered.size()
                  << ") differs from expected (" << originalLen << ").\n";
        recovered.resize(originalLen);   // trim or accept
    }

    // 8. Write output
    utils::writeTextFile(outputPath, recovered);

    std::cout << "Decompressed " << packedBytes.size() << " bytes  →  "
              << recovered.size() << " bytes\n";
    std::cout << "Output written to: " << outputPath << "\n\n";
}
