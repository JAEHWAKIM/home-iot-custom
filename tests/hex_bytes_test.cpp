#include "homeiot/hex_bytes.hpp"

#include <cstdint>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace {

void expectBytes(std::string_view input, const std::vector<std::uint8_t>& expected) {
    if (homeiot::parseHexBytes(input) != expected) {
        throw std::runtime_error("parsed bytes did not match expected bytes");
    }
}

void expectInvalid(std::string_view input) {
    try {
        static_cast<void>(homeiot::parseHexBytes(input));
    } catch (const std::invalid_argument&) {
        return;
    }
    throw std::runtime_error("invalid hexadecimal input was accepted");
}

}  // namespace

int main() {
    expectBytes("", {});
    expectBytes("  \n\t ", {});
    expectBytes("010aff", {0x01, 0x0A, 0xFF});
    expectBytes("0x01 0X0a FF\r\n", {0x01, 0x0A, 0xFF});
    expectBytes("4142 43", {0x41, 0x42, 0x43});
    expectInvalid("1");
    expectInvalid("0x");
    expectInvalid("01 GG");
    expectInvalid("01,02");
}
