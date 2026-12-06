#include "Common.h"

#include "Core/Constexpr/ConstexprMatrix.h"

SOLUTION(2026, 6) {
	using Map = Constexpr::BigMap<u32, std::vector<u32>, 10'000>;

	constexpr Map MakeMap(const std::vector<std::string>& lines) {
		Map map{};

		for (const auto& line : lines) {
			auto split = Constexpr::Split(line, "-");
			u32 key, value;
			Constexpr::ParseNumber(split[0], key);
			auto s2 = Constexpr::Split(split[1], ",");
			for (const auto& s : s2) {
				Constexpr::ParseNumber(s, value);
				map[key].push_back(value);
				map[value].push_back(key);
			}
		}

		return map;
	}

	constexpr std::vector<std::vector<u32>> MakeGrid(const Map& map) {
		auto corners = map.GetAllEntries()
			| std::views::filter([](const auto& entry) { return entry.second.size() == 2; })
			| std::views::transform([](const auto& entry) { return entry.first; })
			| std::ranges::to<std::vector>();

		auto size = static_cast<size_t>(Constexpr::Sqrt(static_cast<f64>(map.GetAllEntries().size())));

		std::vector<std::vector<u32>> grid{ size, std::vector<u32>(size) };
		Constexpr::BigSet<u32, 10'000> seen{};

		grid[0][0] = corners[0];
		seen.insert(corners[0]);
		auto firstEdge = map.at(corners[0])[0];
		grid[0][1] = firstEdge;
		seen.insert(firstEdge);

		for (size_t x = 2; x < size; x++) {
			auto prev = grid[0][x - 1];
			auto neighbors = map.at(prev);
			auto nextIt = neighbors | std::views::filter([&](u32 n) { return map.at(n).size() != 4 && !seen.contains(n); });
			auto next = *nextIt.begin();
			seen.insert(next);
			grid[0][x] = next;
		}

		for (size_t y = 1; y < size; y++) {
			for (size_t x = 0; x < size; x++) {
				auto top = grid[y - 1][x];
				auto nextIt = map.at(top) | std::views::filter([&](u32 n) { return !seen.contains(n); });
				auto next = *nextIt.begin();
				seen.insert(next);
				grid[y][x] = next;
			}
		}

		return grid;
	}

	constexpr size_t Solve(const std::vector<std::string>& lines) {
		auto map = MakeMap(lines);
		auto grid = MakeGrid(map);
		auto size = grid.size();
		return grid[size / 2][size / 2];
	}
	

	constexpr std::string Solve3(const std::vector<std::string>& lines, const std::array<Vec2<s32>, 3>& coords, u32 target) {
		auto map = MakeMap(lines);
		auto grid = MakeGrid(map);
		
		auto findCoords = [target](const auto& grid) {
			std::array<Vec2<s32>, 4> targets{};
			for(size_t row = 0; row < grid.size(); row++) {
				for (size_t col = 0; col < grid[row].size(); col++) {
					auto v = grid[row][col];
					if(v < 4) {
						targets[v - 1] = Vec2{ static_cast<s32>(col), static_cast<s32>(row) };
					}
					if(v == target) {
						targets[3] = Vec2{ static_cast<s32>(col), static_cast<s32>(row) };
					}
				}
			}
			return targets;
		};

		std::string result;
		auto success = Constexpr::ForEachOrientation(grid, [&](const auto& state, std::string& outResult) {
			auto targets = findCoords(state);
			auto d1 = targets[0] - coords[0];
			auto d2 = targets[1] - coords[1];
			auto d3 = targets[2] - coords[2];
			if (d1 == d2 && d2 == d3) {
				outResult = Constexpr::ToString(targets[3] - d1);
				return true;
			}
			return false;
			}, result);

		if(success) {
			return result;
		} else {
			return "Unknown";
		}
	}

	PART(1) {
		return Solve(lines);
	}
	PART(2) {
		auto coords = std::array{
			Vec2{47, 30},
			Vec2{29, 59},
			Vec2{56, 35}
		};
		return Solve3(lines, coords, 2026);
	}
	TEST(1) {
		auto input = std::vector<std::string>{ "7-8", "6-9,8", "1-4,6", "5-7,6,2", "9-2,4", "3-1", "8-3" };
		return Solve(input) == 6;
	}

	TEST(2) {
		auto input = std::vector<std::string>{ "7-8", "6-9,8", "1-4,6", "5-7,6,2", "9-2,4", "3-1", "8-3" };
		auto coords = std::array{
			Vec2{11,20},
			Vec2{10,22},
			Vec2{12,20}
		};
		return Solve3(input, coords, 7) == Constexpr::ToString(Vec2{12,22});
	}
}