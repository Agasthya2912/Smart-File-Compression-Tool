#include "utils.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <iostream>
#include <iomanip>

namespace utils {

// ── Frequency map ─────────────────────────────────────────────────────────────
std::unordered_map<char, int> buildFrequencyMap(const std::string& text) {
    std::unordered_map<char, int> freq;
    for (char c : text) freq[c]++;
    return freq;
}

// ── Bit packing ───────────────────────────────────────────────────────────────
std::vector<unsigned char> bitStringToBytes(const std::string& bits, int& paddingBits) {
    paddingBits = (8 - (bits.size() % 8)) % 8;
    std::string padded = bits + std::string(paddingBits, '0');

    std::vector<unsigned char> bytes;
    bytes.reserve(padded.size() / 8);
    for (size_t i = 0; i < padded.size(); i += 8) {
        unsigned char byte = 0;
        for (int b = 0; b < 8; ++b)
            if (padded[i + b] == '1') byte |= (1 << (7 - b));
        bytes.push_back(byte);
    }
    return bytes;
}

std::string bytesToBitString(const std::vector<unsigned char>& bytes, int paddingBits) {
    std::string bits;
    bits.reserve(bytes.size() * 8);
    for (unsigned char byte : bytes)
        for (int b = 7; b >= 0; --b)
            bits += ((byte >> b) & 1) ? '1' : '0';
    // strip trailing padding
    if (paddingBits > 0 && bits.size() >= (size_t)paddingBits)
        bits.erase(bits.size() - paddingBits);
    return bits;
}

// ── File I/O ──────────────────────────────────────────────────────────────────
std::string readTextFile(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    if (!f) throw std::runtime_error("Cannot open file: " + path);
    std::ostringstream ss;
    ss << f.rdbuf();
    return ss.str();
}

void writeTextFile(const std::string& path, const std::string& content) {
    std::ofstream f(path, std::ios::binary);
    if (!f) throw std::runtime_error("Cannot write file: " + path);
    f << content;
}

void writeBinaryFile(const std::string& path, const std::vector<unsigned char>& data) {
    std::ofstream f(path, std::ios::binary);
    if (!f) throw std::runtime_error("Cannot write binary file: " + path);
    f.write(reinterpret_cast<const char*>(data.data()), data.size());
}

std::vector<unsigned char> readBinaryFile(const std::string& path) {
    std::ifstream f(path, std::ios::binary | std::ios::ate);
    if (!f) throw std::runtime_error("Cannot read binary file: " + path);
    std::streamsize size = f.tellg();
    f.seekg(0);
    std::vector<unsigned char> buf(size);
    f.read(reinterpret_cast<char*>(buf.data()), size);
    return buf;
}

// ── Statistics ────────────────────────────────────────────────────────────────
Stats computeStats(size_t original, size_t compressed) {
    Stats s;
    s.originalBytes   = original;
    s.compressedBytes = compressed;
    s.ratio           = original == 0 ? 1.0 : static_cast<double>(compressed) / original;
    s.spaceSavingPct  = (1.0 - s.ratio) * 100.0;
    return s;
}

void printStats(const Stats& s) {
    std::cout << "\n╔══════════════════════════════════════╗\n";
    std::cout <<   "║       COMPRESSION  STATISTICS        ║\n";
    std::cout <<   "╠══════════════════════════════════════╣\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "║  Original size   : " << std::setw(10) << s.originalBytes   << " bytes    ║\n";
    std::cout << "║  Compressed size : " << std::setw(10) << s.compressedBytes << " bytes    ║\n";
    std::cout << "║  Compression ratio: " << std::setw(9) << s.ratio           << "           ║\n";
    std::cout << "║  Space saving    : " << std::setw(9)  << s.spaceSavingPct  << " %        ║\n";
    std::cout <<   "╚══════════════════════════════════════╝\n\n";
}

} // namespace utils
