#pragma once
#include <string>
#include <unordered_map>
#include <queue>
#include <vector>
#include <memory>

// ─── Huffman Tree Node ────────────────────────────────────────────────────────
struct HuffNode {
    char     ch;
    int      freq;
    std::shared_ptr<HuffNode> left, right;

    HuffNode(char c, int f) : ch(c), freq(f), left(nullptr), right(nullptr) {}
    HuffNode(int f, std::shared_ptr<HuffNode> l, std::shared_ptr<HuffNode> r)
        : ch('\0'), freq(f), left(l), right(r) {}

    bool isLeaf() const { return !left && !right; }
};

// ─── Min-Heap Comparator ──────────────────────────────────────────────────────
struct NodeCmp {
    bool operator()(const std::shared_ptr<HuffNode>& a,
                    const std::shared_ptr<HuffNode>& b) const {
        return a->freq > b->freq;   // min-heap
    }
};

// ─── HuffmanTree class ────────────────────────────────────────────────────────
class HuffmanTree {
public:
    HuffmanTree() : root_(nullptr) {}

    // Build tree from frequency map
    void build(const std::unordered_map<char, int>& freqMap);

    // Populate codeMap with variable-length binary strings
    void generateCodes(std::unordered_map<char, std::string>& codeMap) const;

    // Decode a stream of bits; returns original text
    std::string decode(const std::string& bitStream) const;

    // Serialise / deserialise tree structure (for storing in compressed file)
    std::string  serialise()   const;
    void         deserialise(const std::string& data);

    // Print tree to stdout (visualisation)
    void printTree(int maxDepth = 10) const;

    std::shared_ptr<HuffNode> root() const { return root_; }

private:
    std::shared_ptr<HuffNode> root_;

    void generateCodesHelper(const std::shared_ptr<HuffNode>& node,
                              const std::string& code,
                              std::unordered_map<char, std::string>& codeMap) const;

    void serialiseHelper(const std::shared_ptr<HuffNode>& node,
                         std::string& out) const;

    std::shared_ptr<HuffNode> deserialiseHelper(const std::string& data, size_t& pos) const;

    void printHelper(const std::shared_ptr<HuffNode>& node,
                     const std::string& prefix, bool isLeft, int depth, int maxDepth) const;
};
