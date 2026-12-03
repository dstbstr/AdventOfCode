#include "Common.h"

SOLUTION(2026, 2) {
	// roygbv
	static constexpr auto colors = "roygbv";
	constexpr u64 GetDist(char a, char b) {
		auto lhs = std::find(colors, colors + 6, a);
		auto rhs = std::find(colors, colors + 6, b);
		auto dist = std::distance(lhs, rhs);
		auto result = (6 + dist) % 6;
		return result == 0 ? 6 : result;
	}

	static_assert(GetDist('r', 'r') == 6);
	static_assert(GetDist('r', 'o') == 1);
	static_assert(GetDist('r', 'y') == 2);
	static_assert(GetDist('v', 'r') == 1);

	constexpr u64 GetDist(const std::string& line) {
		u64 result = 0;

		char prev = 'r';
		for (auto c : line) {
			result += GetDist(prev, c);
			prev = c;
		}

		return result;
	}

	static_assert(GetDist("roygbv") == 11);
	static_assert(GetDist("vbgyor") == 30);
	static_assert(GetDist("vvvvvv") == 35);

	constexpr u64 GetMaxDist(const std::string& line) {
		auto sorted = line;
		std::sort(sorted.begin(), sorted.end(), [](char a, char b) {
			return GetDist('r', a) > GetDist('r', b);
		});
		return GetDist(sorted);
	}

	static_assert(GetMaxDist("vrvbvg") == 33);
	static_assert(GetMaxDist("groovyyoyo") == 55);
	static_assert(GetMaxDist("roygbvroygbvroygbv") == 103);

	PART(1) {
		return GetDist(lines[0]);
	}
	PART(2) {
		return GetMaxDist(lines[0]);
	}
}