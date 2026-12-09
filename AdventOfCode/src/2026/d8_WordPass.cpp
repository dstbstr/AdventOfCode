#include "Common.h"

SOLUTION(2026, 8) {
	struct Params {
		std::string Seed;
		u64 Start;
		size_t Len;
	};

	constexpr Params ParseParams(const std::vector<std::string>& lines) {
		Params result{};
		result.Seed = lines[0].substr(6);
		Constexpr::ParseNumber(lines[1].substr(16), result.Start);
		Constexpr::ParseNumber(lines[2].substr(17), result.Len);

		return result;
	}

	constexpr u64 FindRound(u64 k) {
		u64 low = 1;
		u64 high = k;
		while(low < high) {
			const u64 mid = low + (high - low) / 2;
			auto a = mid % 2 == 0 ? mid / 2 : mid;
			auto b = mid % 2 == 0 ? mid + 1 : mid / 2 + 1;
			auto enough = b >= k / a + (k % a != 0);

			if(enough) high = mid;
			else low = mid + 1;
		}

		return low;
	}

	constexpr char FindLetter(const std::string& seed, u64 n) {
		if(n == 0) throw "Position must be 1 based";
		if(n <= seed.size()) return seed[n - 1];

		auto round = FindRound(n - seed.size());
		auto prevRound = round - 1;
		auto triangle = prevRound % 2 == 0 
			? (prevRound / 2) * round 
			: prevRound * (round / 2);

		auto prevLen = seed.size() + triangle;
		auto offset = n - prevLen - 1;
		auto pos = 2 * round - 1 - offset;

		return FindLetter(seed, pos);
	}

	static_assert(FindLetter("abcde", 11) == 'c');
	static_assert(FindLetter("abcde", 60) == 'd');
	static_assert(FindLetter("abcde", 100'000'000'000'060) == 'e');

	constexpr std::string Solve(const std::vector<std::string>& lines, u64 toAdd = 0) {
		auto params = ParseParams(lines);
		params.Start += toAdd;
		std::string result;
		result.resize(params.Len);
		for(size_t i = 0; i < params.Len; i++) {
			result[i] = FindLetter(params.Seed, params.Start + i);
		}

		return result;
	}

	PART(1) {
		return Solve(lines);
	}
	PART(2) {
		return Solve(lines, 100'000'000'000'000);
	}

	constexpr bool TestParse() {
		auto input = std::vector{
			"Seed: abcde"s,
			"Password start : 60"s,
			"Password length : 8"s
		};

		auto params = ParseParams(input);
		return params.Seed == "abcde" && params.Start == 60 && params.Len == 8;
	}
	static_assert(TestParse());

	TEST(1) {
		auto input = std::vector{
			"Seed: abcde"s,
			"Password start : 60"s,
			"Password length : 8"s
		};

		return Solve(input) == "dceacbed";
	}
	TEST(2) {
		auto input = std::vector{
			"Seed: abcde"s,
			"Password start : 60"s,
			"Password length : 8"s
		};

		return Solve(input, 100'000'000'000'000) == "edebcaac";
	}
}