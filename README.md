# SSCC (GS1-128) CLI Validator

C++17 CLI app + Catch2 tests.

- Reads stdin and splits by whitespace into barcode tokens.
- Each barcode must be 20 digits, start with AI "00", contain company prefix "34260311", and have a valid GS1 Mod-10 check digit.
- Prints a human-readable report per barcode and lists all detected issues.
