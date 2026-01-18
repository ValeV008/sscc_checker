#include "sscc/mod10.h"

#include <catch2/catch_test_macros.hpp>

TEST_CASE("GS1 Mod-10 basic cases", "[mod10]") {
  using sscc::gs1_mod10_check_digit;
  using sscc::gs1_mod10_is_valid;

  SECTION("Single zero -> check digit 0; '00' valid") {
    REQUIRE(gs1_mod10_check_digit("0") == 0);
    REQUIRE(gs1_mod10_is_valid("00"));
  }

  SECTION("Single one -> check digit 7; '17' valid") {
    REQUIRE(gs1_mod10_check_digit("1") == 7);
    REQUIRE(gs1_mod10_is_valid("17"));
  }

  SECTION("Too short is invalid") {
    REQUIRE_FALSE(gs1_mod10_is_valid("7"));
    REQUIRE_FALSE(gs1_mod10_is_valid(""));
  }

  SECTION("Non-digit makes invalid") {
    REQUIRE_FALSE(gs1_mod10_is_valid("1A"));
    REQUIRE_FALSE(gs1_mod10_is_valid("A1"));
  }

  SECTION("Known long example computes to 5") {
    // Body 17 digits
    const char* body = "12345678901234567";
    REQUIRE(gs1_mod10_check_digit(body) == 5);
    REQUIRE(gs1_mod10_is_valid("123456789012345675"));
  }
}
