#include "Common.h"

SOLUTION(2019, 6) {
	using Map = Constexpr::Map<std::string, std::string, 10'000>;
	using Cache = Constexpr::Map<std::string, u32, 10'000>;
	using AllSet = Constexpr::Set<std::string, 10'000>;

    constexpr void BuildMap(const auto& lines, Map & outMap, AllSet& outSet) {
        for (const auto& line : lines) {
            auto split = Constexpr::Split(line, ")");
            std::string lhs = std::string(split[0]);
            std::string rhs = std::string(split[1]);
            outMap[rhs] = lhs;
            outSet.insert(lhs);
            outSet.insert(rhs);
        }
    }

    constexpr u32 CalculatePath(const std::string & str, const Map & map, Cache & cache) {
        if (cache.contains(str)) {
            return cache.at(str);
        }
        if (!map.contains(str)) {
            cache[str] = 0;
            return 0;
        }

        auto val = CalculatePath(map.at(str), map, cache) + 1;
        cache[str] = val;
        return val;
    }

    constexpr void BuildData(const auto& lines, Map& outMap, Cache& outCache) {
        AllSet all;
        BuildMap(lines, outMap, all);

        for (const auto& str : all.GetValues()) {
            CalculatePath(str, outMap, outCache);
        }
    }

    constexpr std::string FindCommonAncestor(const Map & map, const Cache & cache, const std::string lhs, const std::string rhs) {
        std::string a = lhs;
        std::string b = rhs;
        while (a != b) {
            if (cache.at(a) < cache.at(b)) {
                b = map.at(b);
            }
            else if (cache.at(b) < cache.at(a)) {
                a = map.at(a);
            }
            else {
                a = map.at(a);
                b = map.at(b);
            }
        }

        return a;
    }

    PART(1) {
        Map map;
        Cache cache;
        BuildData(lines, map, cache);

        auto vals = cache.GetValues();
        return std::accumulate(vals.begin(), vals.end(), 0);
    }

    PART(2) {
        Map map;
        Cache cache;
        BuildData(lines, map, cache);
        auto shared = FindCommonAncestor(map, cache, "YOU", "SAN");

        return cache.at("YOU") + cache.at("SAN") - (cache.at(shared) * 2) - 2;
    }

    TEST(1) {
        std::vector<std::string> lines = {
            "COM)B",
            "B)C",
            "C)D",
            "D)E",
            "E)F",
            "B)G",
            "G)H",
            "D)I",
            "E)J",
            "J)K",
            "K)L",
            "K)YOU",
            "I)SAN"
        };
        Map map;
        Cache cache;
        BuildData(lines, map, cache);
        auto shared = FindCommonAncestor(map, cache, "YOU", "SAN");
        if (cache.at("YOU") + cache.at("SAN") - (cache.at(shared) * 2) - 2 != 4) return false;
        //if (Part2(lines) != "4") return false;

        return true;
    }
}