#pragma once

#include <cstdint>
#include <string_view>
#include <vector>

namespace homeiot {

std::vector<std::uint8_t> parseHexBytes(std::string_view input);

}  // namespace homeiot
