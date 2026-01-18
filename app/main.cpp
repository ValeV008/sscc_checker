#include "sscc/sscc_validator.h"

#include <iostream>
#include <string>

int main() {
  sscc::SsccValidator validator;

  std::string token;

  // User guidance
  std::cerr << "Please enter barcode(s) and press Enter (Ctrl+Z then Enter to finish)." << '\n';
  std::cerr << "> " << std::flush;

  while (std::cin >> token) {
    auto result = validator.validate(token);

    std::cout << "Barcode: " << result.raw << "\n";
    std::cout << "AI: " << (result.ai.empty() ? "(missing)" : result.ai) << "\n";
    std::cout << "SSCC-18: " << (result.sscc18.empty() ? "(missing)" : result.sscc18) << "\n";
    std::cout << "Status: " << (result.is_valid ? "VALID" : "INVALID") << "\n";

    if (!result.errors.empty()) {
      std::cout << "Errors:\n";
      for (const auto& e : result.errors) {
        std::cout << "  - [" << e.code << "] " << e.message << "\n";
      }
    }

    std::cout << "\n";
    // Prompt for next input
    std::cerr << "> " << std::flush;
  }

  return 0;
}
