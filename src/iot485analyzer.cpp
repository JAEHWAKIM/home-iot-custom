#include "homeiot/hex_bytes.hpp"

#include <cctype>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

void printUsage(std::ostream& output) {
    output << "Usage: iot485analyzer [HEX_BYTES]\n"
           << "Provide hexadecimal bytes as one argument or through standard input.\n";
}

void printAnalysis(const std::vector<std::uint8_t>& bytes) {
    std::cout << "Bytes: " << bytes.size() << "\nHEX: ";
    for (std::size_t index = 0; index < bytes.size(); ++index) {
        if (index != 0) {
            std::cout << ' ';
        }
        std::cout << std::uppercase << std::hex << std::setw(2)
                  << std::setfill('0') << static_cast<int>(bytes[index]);
    }

    std::cout << "\nASCII: ";
    for (const auto byte : bytes) {
        const auto character = static_cast<unsigned char>(byte);
        std::cout << (std::isprint(character) ? static_cast<char>(character) : '.');
    }
    std::cout << '\n';
}

}  // namespace

int main(int argc, char* argv[]) {
    if (argc > 2 || (argc == 2 && std::string(argv[1]) == "--help")) {
        printUsage(argc == 2 ? std::cout : std::cerr);
        return argc == 2 ? 0 : 2;
    }

    std::string input;
    if (argc == 2) {
        input = argv[1];
    } else {
        std::ostringstream capture;
        capture << std::cin.rdbuf();
        input = capture.str();
    }

    try {
        printAnalysis(homeiot::parseHexBytes(input));
    } catch (const std::invalid_argument& error) {
        std::cerr << "Invalid capture: " << error.what() << '\n';
        return 2;
    }
    return 0;
}
