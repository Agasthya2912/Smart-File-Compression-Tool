#include "huffman.h"
#include <iostream>
#include <stdexcept>

// ─── Build ────────────────────────────────────────────────────────────────────
void HuffmanTree::build(const std::unordered_map<char, int>& freqMap) {
    if (freqMap.empty())
        throw std::invalid_argument("Frequency map is empty – nothing to compress.");

    std::priority_queue<std::shared_ptr<HuffNode>,
                        std::vector<std::shared_ptr<HuffNode>>,
                        NodeCmp> minHeap;

    // Push one leaf node per unique character
    for (auto& [ch, freq] : freqMap)
        minHeap.push(std::make_shared<HuffNode>(ch, freq));

    // Edge-case: single unique character
    if (minHeap.size() == 1) {
        auto only = minHeap.top(); minHeap.pop();
        root_ = std::make_shared<HuffNode>(only->freq, only, nullptr);
        return;
    }

    // Standard Huffman merge loop  O(n log n)
    while (minHeap.size() > 1) {
        auto left  = minHeap.top(); minHeap.pop();
        auto right = minHeap.top(); minHeap.pop();
        auto parent = std::make_shared<HuffNode>(left->freq + right->freq, left, right);
        minHeap.push(parent);
    }
    root_ = minHeap.top();
}

// ─── Generate codes ───────────────────────────────────────────────────────────
void HuffmanTree::generateCodes(std::unordered_map<char, std::string>& codeMap) const {
    if (!root_) throw std::runtime_error("Tree not built yet.");
    codeMap.clear();
    generateCodesHelper(root_, "", codeMap);
}

void HuffmanTree::generateCodesHelper(const std::shared_ptr<HuffNode>& node,
                                       const std::string& code,
                                       std::unordered_map<char, std::string>& codeMap) const {
    if (!node) return;
    if (node->isLeaf()) {
        codeMap[node->ch] = code.empty() ? "0" : code;   // handle single-char files
        return;
    }
    generateCodesHelper(node->left,  code + "0", codeMap);
    generateCodesHelper(node->right, code + "1", codeMap);
}

// ─── Decode ───────────────────────────────────────────────────────────────────
std::string HuffmanTree::decode(const std::string& bitStream) const {
    if (!root_) throw std::runtime_error("Tree not built yet.");
    std::string result;
    auto current = root_;
    for (char bit : bitStream) {
        current = (bit == '0') ? current->left : current->right;
        if (!current) throw std::runtime_error("Invalid bit-stream during decoding.");
        if (current->isLeaf()) {
            result += current->ch;
            current = root_;
        }
    }
    return result;
}

// ─── Serialise (pre-order) ────────────────────────────────────────────────────
// Format: '1' + char  for leaf,  '0' for internal node
std::string HuffmanTree::serialise() const {
    std::string out;
    serialiseHelper(root_, out);
    return out;
}

void HuffmanTree::serialiseHelper(const std::shared_ptr<HuffNode>& node,
                                   std::string& out) const {
    if (!node) return;
    if (node->isLeaf()) {
        out += '1';
        out += node->ch;
    } else {
        out += '0';
        serialiseHelper(node->left,  out);
        serialiseHelper(node->right, out);
    }
}

// ─── Deserialise ─────────────────────────────────────────────────────────────
void HuffmanTree::deserialise(const std::string& data) {
    size_t pos = 0;
    root_ = deserialiseHelper(data, pos);
}

std::shared_ptr<HuffNode> HuffmanTree::deserialiseHelper(const std::string& data,
                                                          size_t& pos) const {
    if (pos >= data.size()) throw std::runtime_error("Corrupt tree serialisation.");
    char marker = data[pos++];
    if (marker == '1') {
        if (pos >= data.size()) throw std::runtime_error("Corrupt tree serialisation (leaf).");
        char ch = data[pos++];
        return std::make_shared<HuffNode>(ch, 0);
    }
    // Internal node
    auto left  = deserialiseHelper(data, pos);
    auto right = deserialiseHelper(data, pos);
    return std::make_shared<HuffNode>(0, left, right);
}

// ─── Visualise ───────────────────────────────────────────────────────────────
void HuffmanTree::printTree(int maxDepth) const {
    if (!root_) { std::cout << "(empty tree)\n"; return; }
    printHelper(root_, "", false, 0, maxDepth);
}

void HuffmanTree::printHelper(const std::shared_ptr<HuffNode>& node,
                               const std::string& prefix, bool isLeft,
                               int depth, int maxDepth) const {
    if (!node || depth > maxDepth) return;
    std::cout << prefix;
    std::cout << (isLeft ? "├── " : "└── ");
    if (node->isLeaf()) {
        char display = (node->ch == '\n') ? 'N' :
                       (node->ch == ' ')  ? '_' :
                       (node->ch == '\t') ? 'T' : node->ch;
        std::cout << "['" << display << "' freq=" << node->freq << "]\n";
    } else {
        std::cout << "(freq=" << node->freq << ")\n";
    }
    std::string newPrefix = prefix + (isLeft ? "│   " : "    ");
    printHelper(node->left,  newPrefix, true,  depth + 1, maxDepth);
    printHelper(node->right, newPrefix, false, depth + 1, maxDepth);
}
