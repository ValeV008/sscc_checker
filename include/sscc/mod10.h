#pragma once

#include <string_view>

namespace sscc {

// GS1 Mod-10 check digit calculation for a numeric string.
//
// Input should contain digits only.
// Returns value in [0,9].
int gs1_mod10_check_digit(std::string_view digits_without_check);

// Returns true if digits_with_check is numeric and its last digit matches the GS1 Mod-10 check digit
// computed from all preceding digits.
bool gs1_mod10_is_valid(std::string_view digits_with_check);

} // namespace sscc
