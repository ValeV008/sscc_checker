#include "sscc/mod10.h"

#include <cctype>

namespace sscc {

int gs1_mod10_check_digit(std::string_view digits_without_check) {
  // GS1 Mod-10: starting from the rightmost digit, apply weights 3,1,3,1,...
  int sum = 0;
  bool weight_three = true;
  for (auto it = digits_without_check.rbegin(); it != digits_without_check.rend(); ++it) {
    const char c = *it;
    const int d = c - '0';
    sum += d * (weight_three ? 3 : 1);
    weight_three = !weight_three;
  }
  const int mod = sum % 10;
  return (mod == 0) ? 0 : (10 - mod);
}

bool gs1_mod10_is_valid(std::string_view digits_with_check) {
  if (digits_with_check.size() < 2) return false;
  for (char c : digits_with_check) {
    if (!std::isdigit(static_cast<unsigned char>(c))) return false;
  }
  const auto body = digits_with_check.substr(0, digits_with_check.size() - 1);
  const int expected = gs1_mod10_check_digit(body);
  const int actual = digits_with_check.back() - '0';
  return expected == actual;
}

} // namespace sscc
