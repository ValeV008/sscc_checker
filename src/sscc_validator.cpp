#include "sscc/sscc_validator.h"

#include "sscc/mod10.h"

#include <algorithm>
#include <cctype>

namespace sscc {

namespace {

bool is_all_digits(std::string_view s) {
  return std::all_of(s.begin(), s.end(), [](char c) {
    return std::isdigit(static_cast<unsigned char>(c)) != 0;
  });
}

void add_error(ValidationResult& r, std::string code, std::string message) {
  r.errors.push_back(ValidationError{std::move(code), std::move(message)});
}

} // namespace

ValidationResult SsccValidator::validate(std::string_view token) const {
  ValidationResult r;
  r.raw = std::string(token);

  if (token.empty()) {
    add_error(r, "empty", "Empty input token");
    r.is_valid = false;
    return r;
  }

  if (!is_all_digits(token)) {
    add_error(r, "nondigit", "Barcode must contain digits only");
  }

  if (token.size() != 20) {
    add_error(r, "length", "Barcode must be exactly 20 digits (AI + SSCC-18)");
  }

  if (token.size() >= 2) {
    r.ai = std::string(token.substr(0, 2));
    if (token.substr(0, 2) != kExpectedAI) {
      add_error(r, "ai", "Application Identifier must be \"00\" for SSCC");
    }
  } else {
    add_error(r, "ai", "Missing Application Identifier (expected 2 leading digits)");
  }

  if (token.size() >= 20) {
    r.sscc18 = std::string(token.substr(2, 18));
    // Company prefix is digits 4-11 overall -> positions 1-8 within sscc18 after extension digit.
    if (r.sscc18.size() == 18) {
      const auto extension = std::string_view(r.sscc18).substr(0, 1);
      (void)extension; // currently not validated beyond digits-only (already covered)

      const auto prefix = std::string_view(r.sscc18).substr(1, kCompanyPrefix.size());
      if (prefix != kCompanyPrefix) {
        add_error(r, "company_prefix", "Company prefix must be \"34260311\"");
      }

      if (!gs1_mod10_is_valid(r.sscc18)) {
        add_error(r, "check_digit", "Invalid GS1 Mod-10 check digit in SSCC-18 payload");
      }
    }
  } else {
    add_error(r, "payload", "Missing SSCC-18 payload (requires 18 digits after the AI)");
  }

  r.is_valid = r.errors.empty();
  return r;
}

} // namespace sscc
