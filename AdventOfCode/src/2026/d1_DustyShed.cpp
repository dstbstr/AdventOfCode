#include "Common.h"

SOLUTION(2026, 1) {
	constexpr u64 Solve(const std::vector<std::string>&lines, auto cmp) {
		auto nums = ParseLinesAsNumbers<u64>(lines);
		std::array<u32, 1000> counts{};
		for (auto n : nums) {
			counts[n]++;
		}

		using Entry = std::pair<size_t, u32>;
		auto pairs = counts
			| std::views::enumerate
			| std::views::filter([](const auto& entry) { return std::get<1>(entry) > 0; })
			| std::views::transform([](const auto& entry) { return std::make_pair(std::get<0>(entry), std::get<1>(entry)); })
			| std::ranges::to<std::vector<Entry>>();

		std::ranges::partial_sort(pairs, pairs.begin() + 3, cmp, &Entry::second);
		return std::ranges::fold_left(pairs
			| std::views::take(3)
			| std::views::transform([](const Entry& entry) { return entry.first; }),
			1ull, std::multiplies<>{});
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