#include "sscc/sscc_validator.h"
#include "sscc/mod10.h"

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <string>

namespace {

bool has_error_code(const sscc::ValidationResult& r, const char* code) {
  return std::any_of(r.errors.begin(), r.errors.end(), [&](const sscc::ValidationError& e) {
    return e.code == code;
  });
}

std::string make_valid_sscc18_with_prefix(const std::string& prefix8, char extension_digit = '0', const std::string& serial8 = "00000000") {
  // Build 17-digit body: ext (1) + company prefix (8) + serial (8)
  std::string body;
  body.reserve(17);
  body.push_back(extension_digit);
  body += prefix8;
  body += serial8;
  const int cd = sscc::gs1_mod10_check_digit(body);
  return body + static_cast<char>('0' + cd);
}

} // namespace

TEST_CASE("Empty input returns only 'empty'", "[validator][edge]") {
  sscc::SsccValidator v;
  auto r = v.validate("");
  REQUIRE_FALSE(r.is_valid);
  REQUIRE(has_error_code(r, "empty"));
  REQUIRE_FALSE(has_error_code(r, "ai"));
  REQUIRE_FALSE(has_error_code(r, "payload"));
  REQUIRE_FALSE(has_error_code(r, "length"));
}

TEST_CASE("Too short input (19 digits)", "[validator][edge]") {
  sscc::SsccValidator v;
  // "00" + 17 digits only
  std::string token = std::string("00") + std::string(17, '0');
  auto r = v.validate(token);
  REQUIRE_FALSE(r.is_valid);
  REQUIRE(has_error_code(r, "length"));
  REQUIRE(has_error_code(r, "payload"));
  REQUIRE_FALSE(has_error_code(r, "ai"));
}

TEST_CASE("Too long input (21 digits) with otherwise valid payload", "[validator][edge]") {
  sscc::SsccValidator v;
  const std::string prefix = std::string(sscc::SsccValidator::kCompanyPrefix);
  const std::string sscc18 = make_valid_sscc18_with_prefix(prefix);
  // Append an extra trailing digit to make 21 total
  std::string token = std::string("00") + sscc18 + "0";
  auto r = v.validate(token);
  REQUIRE_FALSE(r.is_valid);
  REQUIRE(has_error_code(r, "length"));
  REQUIRE_FALSE(has_error_code(r, "ai"));
  REQUIRE_FALSE(has_error_code(r, "company_prefix"));
  REQUIRE_FALSE(has_error_code(r, "check_digit"));
}

TEST_CASE("Single digit input reports ai, length, payload", "[validator][edge]") {
  sscc::SsccValidator v;
  auto r = v.validate("0");
  REQUIRE_FALSE(r.is_valid);
  REQUIRE(has_error_code(r, "length"));
  REQUIRE(has_error_code(r, "ai"));
  REQUIRE(has_error_code(r, "payload"));
  REQUIRE_FALSE(has_error_code(r, "nondigit"));
}

TEST_CASE("End-to-end valid token", "[validator][happy]") {
  sscc::SsccValidator v;
  const std::string prefix = std::string(sscc::SsccValidator::kCompanyPrefix);
  const std::string sscc18 = make_valid_sscc18_with_prefix(prefix, '0', "12345678");
  const std::string token = std::string("00") + sscc18;
  auto r = v.validate(token);
  REQUIRE(r.is_valid);
  REQUIRE(r.errors.empty());
  REQUIRE(r.ai == "00");
  REQUIRE(r.sscc18 == sscc18);
}

TEST_CASE("Wrong AI but otherwise valid -> only 'ai' error", "[validator][edge]") {
  sscc::SsccValidator v;
  const std::string prefix = std::string(sscc::SsccValidator::kCompanyPrefix);
  const std::string sscc18 = make_valid_sscc18_with_prefix(prefix, '5', "87654321");
  const std::string token = std::string("01") + sscc18; // wrong AI
  auto r = v.validate(token);
  REQUIRE_FALSE(r.is_valid);
  REQUIRE(has_error_code(r, "ai"));
  REQUIRE_FALSE(has_error_code(r, "company_prefix"));
  REQUIRE_FALSE(has_error_code(r, "check_digit"));
  REQUIRE_FALSE(has_error_code(r, "length"));
}

TEST_CASE("Non-digit inside payload triggers nondigit and check_digit", "[validator][edge]") {
  sscc::SsccValidator v;
  const std::string prefix = std::string(sscc::SsccValidator::kCompanyPrefix);
  std::string sscc18 = make_valid_sscc18_with_prefix(prefix);
  sscc18[10] = 'A'; // introduce a non-digit in the serial part
  const std::string token = std::string("00") + sscc18;
  auto r = v.validate(token);
  REQUIRE_FALSE(r.is_valid);
  REQUIRE(has_error_code(r, "nondigit"));
  REQUIRE(has_error_code(r, "check_digit"));
  REQUIRE_FALSE(has_error_code(r, "company_prefix"));
}

TEST_CASE("Wrong company prefix but valid check digit", "[validator][edge]") {
  sscc::SsccValidator v;
  const std::string wrong_prefix = "12345678"; // 8 digits, wrong vs expected
  const std::string sscc18 = make_valid_sscc18_with_prefix(wrong_prefix);
  const std::string token = std::string("00") + sscc18;
  auto r = v.validate(token);
  REQUIRE_FALSE(r.is_valid);
  REQUIRE(has_error_code(r, "company_prefix"));
  REQUIRE_FALSE(has_error_code(r, "ai"));
  // Check digit should still be correct, since we computed it from the body we built
  REQUIRE_FALSE(has_error_code(r, "check_digit"));
}
