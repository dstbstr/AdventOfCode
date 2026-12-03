#include "Common.h"

SOLUTION(2026, 1) {
	constexpr size_t Solve(const std::vector<std::string>& lines, auto cmp) {
		auto nums = ParseLinesAsNumbers<u64>(lines);
		std::array<u32, 1000> counts{};
		for (auto n : nums) {
			counts[n]++;
		}
		std::vector<std::pair<size_t, u32>> pairs;
		for (size_t i = 0; i < counts.size(); i++) {
			if (counts[i] > 0) {
				pairs.emplace_back(i, counts[i]);
			}
		}

		std::partial_sort(pairs.begin(), pairs.begin() + 3, pairs.end(), [&cmp](const auto& a, const auto& b) {
			return cmp(a.second, b.second);
		});
		return pairs[0].first * pairs[1].first * pairs[2].first;
	}

	PART(1) {
		return Solve(lines, std::greater());
	}
	PART(2) {
		return Solve(lines, std::less());
	}

	static_assert(Solve({
		"57",
		"57",
		"55",
		"57",
		"76",
		"78",
		"57",
		"45",
		"43",
		"78",
		"43",
		"76",
		"43",
		"78",
		"57",
		"45",
		"57",
		"76",
		"43",
		"43",
		"76"
		}, std::greater()) == 186276);

	static_assert(Solve({
		"57",
		"57",
		"55",
		"57",
		"76",
		"78",
		"57",
		"45",
		"43",
		"78",
		"43",
		"76",
		"43",
		"78",
		"57",
		"45",
		"57",
		"76",
		"43",
		"43",
		"76"
		}, std::less()) == 193050);
}