#include "Common.h"

SOLUTION(2018, 3) {

    struct Rect {
        u32 Id{ 0 };
        UCoord TopLeft{ 0, 0 };
        UCoord BottomRight{ 0, 0 };
    };

    //#123 @ 3,2: 5x4
    constexpr Rect ParseRect(std::string_view line) {
        auto split = Constexpr::Split(line, " ");
        auto posSplit = Constexpr::Split(split[2], ",");
        auto result = Rect {
			.Id = Constexpr::ParseNumber<u32>(split[0].substr(1)),
            .TopLeft = {
				Constexpr::ParseNumber<u32>(posSplit[0]), 
				Constexpr::ParseNumber<u32>(posSplit[1].substr(0, posSplit[1].size() - 1))
            }
        };

        auto hwSplit = Constexpr::Split(split[3], "x");
        auto width = Constexpr::ParseNumber<u32>(hwSplit[0]);
        auto height = Constexpr::ParseNumber<u32>(hwSplit[1]);

        result.BottomRight = { result.TopLeft.X + width - 1, result.TopLeft.Y + height - 1 };
        return result;
    }

    constexpr bool Intersects(const Rect & lhs, const Rect & rhs) {
        return lhs.BottomRight.Y >= rhs.TopLeft.Y &&
            rhs.BottomRight.Y >= lhs.TopLeft.Y &&
            lhs.BottomRight.X >= rhs.TopLeft.X &&
            lhs.TopLeft.X <= rhs.BottomRight.X;
    }

    PART(1) {
        auto rects = ParseLines(lines, ParseRect);

        auto fabric = new std::array<std::array<u32, 1001>, 1001>();

        for (const auto& rect : rects) {
            for (auto x = rect.TopLeft.X; x <= rect.BottomRight.X; x++) {
                for (auto y = rect.TopLeft.Y; y <= rect.BottomRight.Y; y++) {
                    (*fabric)[x][y]++;
                }
            }
        }

        auto count = std::accumulate(fabric->begin(), fabric->end(), 0ull, [](size_t running, const auto& row) { 
            return running + std::count_if(row.begin(), row.end(), [](u32 v) { return v > 1; }); 
        });
        delete fabric;
        return count;

    }

    PART(2) {
        auto rects = ParseLines(lines, ParseRect);

        for (size_t i = 0u; i < rects.size(); i++) {
            bool found = false;
            for (size_t j = 0u; j < rects.size(); j++) {
                if (i == j) continue;
                if (Intersects(rects[i], rects[j])) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                return rects[i].Id;
            }
        }
        throw "Not Found";
    }

    static_assert(Intersects(ParseRect("#1 @ 1,3: 4x4"), ParseRect("#2 @ 3,1: 4x4")));

    TEST(1) {
        std::vector<std::string> lines = {
            "#1 @ 1,3: 4x4",
            "#2 @ 3,1: 4x4",
            "#3 @ 5,5: 2x2"
        };

        auto rects = ParseLines(lines, ParseRect);
        if (!Intersects(rects[0], rects[1])) return false;
        return true;
    }
}