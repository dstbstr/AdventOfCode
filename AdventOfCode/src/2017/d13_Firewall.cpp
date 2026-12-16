#include "Common.h"

SOLUTION(2017, 13) {
    using Scanner = std::pair<u32, u32>;

    constexpr Scanner ParseScanner(std::string_view line) {
        auto s = Constexpr::Split(line, ": ");
        return {
            Constexpr::ParseNumber<u32>(s[0]),
            Constexpr::ParseNumber<u32>(s[1])
        };
    }

    constexpr bool Caught(const Scanner& scanner, u32 delay = 0) {
        auto [layer, depth] = scanner;
        return (delay + layer) % ((depth - 1) * 2) == 0;
    }

    PART(1) {
        u32 total = 0;
        auto scanners = ParseLines(lines, ParseScanner);
        for (const auto& scanner : scanners) {
            if (Caught(scanner)) total += scanner.first * scanner.second;
        }
        return total;
    }

    PART(2) {
        auto scanners = ParseLines(lines, ParseScanner);
        u32 delay = 0;
        while (std::any_of(scanners.begin(), scanners.end(), [delay](auto const& scanner) {
            return Caught(scanner, delay);
        })) {
            ++delay;
        }

        return delay;
    }
}