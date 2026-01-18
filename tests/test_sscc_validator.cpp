#include "sscc/sscc_validator.h"

#include <catch2/catch_test_macros.hpp>

#include <algorithm>

namespace {

bool has_error_code(const sscc::ValidationResult& r, const char* code) {
  return std::any_of(r.errors.begin(), r.errors.end(), [&](const sscc::ValidationError& e) {
    return e.code == code;
  });
}

} // namespace

TEST_CASE("Sample barcodes from task: structural checks", "[samples]") {
  sscc::SsccValidator v;

  const char* ex1 = "00034260311130776594";
  const char* ex2 = "02044260311130776512";
  const char* ex3 = "00034260311130776144";
  const char* ex4 = "00034260311130776570";
  const char* ex5 = "0003426031113077646";
  const char* ex6 = "00034260321130774636";

  SECTION("Example 2 has wrong AI") {
    auto r = v.validate(ex2);
    REQUIRE_FALSE(r.is_valid);
    REQUIRE(has_error_code(r, "ai"));
  }

  SECTION("Example 5 has wrong length") {
    auto r = v.validate(ex5);
    REQUIRE_FALSE(r.is_valid);
    REQUIRE(has_error_code(r, "length"));
  }

  SECTION("Example 6 has wrong company prefix") {
    auto r = v.validate(ex6);
    REQUIRE_FALSE(r.is_valid);
    REQUIRE(has_error_code(r, "company_prefix"));
  }

  SECTION("Examples 1/3/4 have correct AI and prefix format") {
    for (const char* ex : {ex1, ex3, ex4}) {
      auto r = v.validate(ex);
      REQUIRE_FALSE(has_error_code(r, "ai"));
      REQUIRE_FALSE(has_error_code(r, "length"));
      REQUIRE_FALSE(has_error_code(r, "company_prefix"));
    }
  }
}

TEST_CASE("Basic input validation", "[validator]") {
  sscc::SsccValidator v;

  SECTION("Non-digit characters are rejected") {
    auto r = v.validate("00ABC");
    REQUIRE_FALSE(r.is_valid);
    REQUIRE(has_error_code(r, "nondigit"));
  }
}
