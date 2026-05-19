#pragma once
#include <string>
#include <unordered_map>
#include <vector>

namespace utils {

// ── Frequency analysis ────────────────────────────────────────────────────────
std::unordered_map<char, int> buildFrequencyMap(const std::string& text);

// ── Bit packing helpers ───────────────────────────────────────────────────────
// Convert a binary-string (e.g. "010110") into packed bytes + padding count
std::vector<unsigned char> bitStringToBytes(const std::string& bits, int& paddingBits);

// Convert packed bytes back to binary-string, stripping padding
std::string bytesToBitString(const std::vector<unsigned char>& bytes, int paddingBits);

// ── File I/O ──────────────────────────────────────────────────────────────────
std::string  readTextFile  (const std::string& path);
void         writeTextFile (const std::string& path, const std::string& content);
void         writeBinaryFile(const std::string& path, const std::vector<unsigned char>& data);
std::vector<unsigned char> readBinaryFile(const std::string& path);

// ── Statistics ────────────────────────────────────────────────────────────────
struct Stats {
    size_t originalBytes;
    size_t compressedBytes;
    double ratio;          // compressed / original  (< 1 means compression gained)
    double spaceSavingPct; // (1 - ratio) * 100
};
Stats computeStats(size_t original, size_t compressed);
void  printStats(const Stats& s);

} // namespace utils
