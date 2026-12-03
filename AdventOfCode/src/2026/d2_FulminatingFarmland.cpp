#include "Common.h"

SOLUTION(2026, 2) {
	static constexpr std::string_view colors = "roygbv";
	constexpr u64 GetDist(char a, char b) {
		auto from = colors.find(a);
		auto to = colors.find(b);
		return to > from ? to - from : colors.size() - (from - to);
	}

	static_assert(GetDist('r', 'r') == 6);
	static_assert(GetDist('r', 'o') == 1);
	static_assert(GetDist('r', 'y') == 2);
	static_assert(GetDist('v', 'r') == 1);

	constexpr u64 GetDist(std::string_view line) {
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

	constexpr u64 GetMaxDist(std::string_view line) {
		std::array<u64, colors.size()> counts{};
		for(auto c : line) {
			counts[colors.find(c)]++;
		}

		u64 result = 0;
		auto prev = 'r';
		auto addColor = [&](size_t index) {
			if(counts[index] == 0) return;
			result += GetDist(prev, colors[index]);
			result += (counts[index] - 1) * colors.size();
			prev = colors[index];
		};

		addColor(0); // 'r'
		for(size_t i = colors.size(); i -- > 1;) {
			addColor(i);
		}
		return result;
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