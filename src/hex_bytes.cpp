#include "homeiot/hex_bytes.hpp"

#include <stdexcept>

namespace homeiot {
namespace {

int hexValue(char character) {
    if (character >= '0' && character <= '9') {
        return character - '0';
    }
    if (character >= 'a' && character <= 'f') {
        return character - 'a' + 10;
    }
    if (character >= 'A' && character <= 'F') {
        return character - 'A' + 10;
    }
    return -1;
}

}  // namespace

std::vector<std::uint8_t> parseHexBytes(std::string_view input) {
    std::vector<std::uint8_t> bytes;
    std::size_t position = 0;

    while (position < input.size()) {
        while (position < input.size() &&
               (input[position] == ' ' || input[position] == '\t' ||
                input[position] == '\n' || input[position] == '\r')) {
            ++position;
        }
        if (position == input.size()) {
            break;
        }

        const auto tokenStart = position;
        while (position < input.size() &&
               input[position] != ' ' && input[position] != '\t' &&
               input[position] != '\n' && input[position] != '\r') {
            ++position;
        }

        auto token = input.substr(tokenStart, position - tokenStart);
        if (token.size() >= 2 && token[0] == '0' &&
            (token[1] == 'x' || token[1] == 'X')) {
            token.remove_prefix(2);
        }
        if (token.empty() || token.size() % 2 != 0) {
            throw std::invalid_argument("hex byte input must contain pairs of hexadecimal digits");
        }

        for (std::size_t digit = 0; digit < token.size(); digit += 2) {
            const int high = hexValue(token[digit]);
            const int low = hexValue(token[digit + 1]);
            if (high < 0 || low < 0) {
                throw std::invalid_argument("hex byte input contains a non-hexadecimal character");
            }
            bytes.push_back(static_cast<std::uint8_t>((high << 4) | low));
        }
    }

    return bytes;
}

}  // namespace homeiot
