/*  main.cpp – Smart File Compression Tool using Huffman Encoding
 *
 *  Usage:
 *    ./huffpress -c <input>  <output.huff>      Compress
 *    ./huffpress -d <input.huff> <output>       Decompress
 *    ./huffpress -t <input>                     Show Huffman tree + codes
 *    ./huffpress -i                             Interactive menu
 */

#include "huffman.h"
#include "utils.h"
#include <iostream>
#include <string>
#include <iomanip>

// Forward declarations (defined in compressor.cpp / decompressor.cpp)
void compress  (const std::string& inputPath, const std::string& outputPath);
void decompress(const std::string& inputPath, const std::string& outputPath);

// ── Tree visualiser (standalone) ──────────────────────────────────────────────
static void showTree(const std::string& inputPath) {
    auto text    = utils::readTextFile(inputPath);
    auto freqMap = utils::buildFrequencyMap(text);
    HuffmanTree tree;
    tree.build(freqMap);

    std::unordered_map<char, std::string> codes;
    tree.generateCodes(codes);

    std::cout << "\n── Huffman Tree ──────────────────────────────\n";
    tree.printTree();

    std::cout << "\n── Code Table ────────────────────────────────\n";
    std::cout << std::left << std::setw(8) << "Char"
              << std::setw(8) << "Freq"
              << "Code\n"
              << std::string(40, '-') << "\n";
    for (auto& [ch, code] : codes) {
        char display = (ch == '\n') ? 'N' : (ch == ' ') ? '_' : (ch == '\t') ? 'T' : ch;
        std::cout << std::setw(8) << display
                  << std::setw(8) << freqMap.at(ch)
                  << code << "\n";
    }
    std::cout << std::string(40, '-') << "\n";
}

// ── Interactive menu ──────────────────────────────────────────────────────────
static void interactiveMenu() {
    while (true) {
        std::cout << "\n╔═══════════════════════════════════════╗\n";
        std::cout <<   "║   HUFFMAN COMPRESSION TOOL  v1.0      ║\n";
        std::cout <<   "╠═══════════════════════════════════════╣\n";
        std::cout <<   "║  1. Compress a file                   ║\n";
        std::cout <<   "║  2. Decompress a file                 ║\n";
        std::cout <<   "║  3. Visualise Huffman tree            ║\n";
        std::cout <<   "║  4. Exit                              ║\n";
        std::cout <<   "╚═══════════════════════════════════════╝\n";
        std::cout << "Choice: ";

        int choice;
        if (!(std::cin >> choice)) break;
        std::cin.ignore();

        std::string src, dst;
        switch (choice) {
            case 1:
                std::cout << "Input file  : "; std::getline(std::cin, src);
                std::cout << "Output file : "; std::getline(std::cin, dst);
                try { compress(src, dst); }
                catch (const std::exception& e) { std::cerr << "Error: " << e.what() << "\n"; }
                break;
            case 2:
                std::cout << "Input file  : "; std::getline(std::cin, src);
                std::cout << "Output file : "; std::getline(std::cin, dst);
                try { decompress(src, dst); }
                catch (const std::exception& e) { std::cerr << "Error: " << e.what() << "\n"; }
                break;
            case 3:
                std::cout << "Input file  : "; std::getline(std::cin, src);
                try { showTree(src); }
                catch (const std::exception& e) { std::cerr << "Error: " << e.what() << "\n"; }
                break;
            case 4:
                std::cout << "Goodbye!\n"; return;
            default:
                std::cout << "Invalid choice.\n";
        }
    }
}

// ── main ──────────────────────────────────────────────────────────────────────
int main(int argc, char* argv[]) {
    try {
        if (argc == 1 || (argc == 2 && std::string(argv[1]) == "-i")) {
            interactiveMenu();
            return 0;
        }

        std::string mode = argv[1];

        if (mode == "-c" && argc == 4) {
            compress(argv[2], argv[3]);
        } else if (mode == "-d" && argc == 4) {
            decompress(argv[2], argv[3]);
        } else if (mode == "-t" && argc == 3) {
            showTree(argv[2]);
        } else {
            std::cerr << "Usage:\n"
                      << "  ./huffpress -c <input>      <output.huff>   Compress\n"
                      << "  ./huffpress -d <input.huff> <output>        Decompress\n"
                      << "  ./huffpress -t <input>                      Show tree\n"
                      << "  ./huffpress -i                              Interactive\n";
            return 1;
        }
    } catch (const std::exception& e) {
        std::cerr << "\nFatal error: " << e.what() << "\n";
        return 2;
    }
    return 0;
}
