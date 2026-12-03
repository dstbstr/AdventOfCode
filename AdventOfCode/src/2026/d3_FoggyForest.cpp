#include "Common.h"

SOLUTION(2026, 3) {
	constexpr std::vector<RowCol> GetTrees(const std::vector<std::string>&lines) {
		std::vector<RowCol> trees;
		for (size_t row = 0; row < lines.size(); row++) {
			for (size_t col = 0; col < lines[row].size(); col++) {
				if (lines[row][col] == '#') {
					trees.emplace_back(row, col);
				}
			}
		}
		return trees;
	}

	constexpr size_t Solve(const std::vector<std::string>& lines) {
		const auto& trees = GetTrees(lines);

		size_t result = 0;
		for(const auto& a : trees) {
			for (const auto& b : trees) {
				if(b.Row <= a.Row || b.Col <= a.Col) continue;
				if(b.Row - a.Row != b.Col - a.Col) continue;

				if(lines[a.Row][b.Col] == '#' && lines[b.Row][a.Col] == '#') {
					result++;
				}
			}
		}

		return result;
	}

	constexpr size_t Solve2(const std::vector<std::string>& lines) {
		const auto& trees = GetTrees(lines);
		size_t result = 0;
		auto limits = Vec2<s32>{ static_cast<s32>(lines[0].size()), static_cast<s32>(lines.size()) };

		for(size_t i = 0; i < trees.size(); i++) {
			for (size_t j = i + 1; j < trees.size(); j++) {
				const auto& a = trees[i];
				const auto& b = trees[j];
				if(b.Row <= a.Row || b.Col < a.Col) continue;

				auto aRow = static_cast<s32>(a.Row);
				auto aCol = static_cast<s32>(a.Col);
				auto bRow = static_cast<s32>(b.Row);
				auto bCol = static_cast<s32>(b.Col);

				auto dr = bRow - aRow;
				auto dc = bCol - aCol;

				auto cRow = aRow - dc;
				auto cCol = aCol + dr;
				auto dRow = bRow - dc;
				auto dCol = bCol + dr;
				/*
				if( cRow < 0 || cRow >= limits.Y ||
					cCol < 0 || cCol >= limits.X ||
					dRow < 0 || dRow >= limits.Y ||
					dCol < 0 || dCol >= limits.X ) continue;
					*/
				if(cRow < 0 || dCol >= limits.Y) continue;

				auto c = RowCol{ static_cast<size_t>(cRow), static_cast<size_t>(cCol) };
				auto d = RowCol{ static_cast<size_t>(dRow), static_cast<size_t>(dCol) };
				if(lines[c.Row][c.Col] == '#' && lines[d.Row][d.Col] == '#') {
					result++;
				}
			}
		}
		return result;
	}

	PART(1) {
		return Solve(lines);
	}
	PART(2) {
		return Solve2(lines);
	}

	static_assert(Solve({
		"#...#",
		".....",
		".....",
		".....",
		"#...#"
	}) == 1);
	static_assert(Solve({
		".#..#",
		".....",
		".....",
		".#..#"
		}) == 1);

	static_assert(Solve({
		".....",
		".....",
		".....",
		".##..",
		".##..",
		"....."
		}) == 1);

	static_assert(Solve({
		"#.###",
		".##.#",
		"##.##",
		".#.#.",
		".##.# "
		}) == 1);

	static_assert(Solve({
		"#.#.#",
		".....",
		"#.#.#",
		".....",
		"#.#.#"
	}) == 5);

	static_assert(Solve({
		"#####",
		"#####",
		"#####",
		"#####",
		"#####"
	}) == 30);

	static_assert(Solve2({
		"#####",
		"#####",
		"#####",
		"#####",
		"#####"
	}) == 50);

}