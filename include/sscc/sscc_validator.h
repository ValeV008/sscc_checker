#pragma once

#include <string>
#include <string_view>
#include <vector>

namespace sscc {

struct ValidationError {
  // Machine-friendly code (stable for tests).
  std::string code;
  // Human-friendly message.
  std::string message;
};

struct ValidationResult {
  std::string raw;                 // original token
  bool is_valid = false;
  std::string ai;                  // expected "00"
  std::string sscc18;              // 18 digits payload (if parseable)
  std::vector<ValidationError> errors;
};

class SsccValidator {
public:
  static constexpr std::string_view kExpectedAI = "00";
  static constexpr std::string_view kCompanyPrefix = "34260311";

  ValidationResult validate(std::string_view token) const;
};

} // namespace sscc
