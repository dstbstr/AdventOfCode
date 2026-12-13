#include "Common.h"
//#include "Core/Algorithms/AStar.h"
#include "Core/Algorithms/AStar2.h"

namespace Year2026Day10 {
	struct State {
		std::vector<RowCol> Robots;

		constexpr bool operator==(const State& other) const {
			return Robots == other.Robots;
		}
		constexpr bool operator<(const State& other) const {
			return Robots < other.Robots;
		}
	};
}
namespace Constexpr {
	template<>
	struct Hasher<Year2026Day10::State> {
		constexpr size_t operator()(const Year2026Day10::State& state) const {
			return Hasher<std::vector<RowCol>>()(state.Robots);
		}
	};
}

SOLUTION(2026, 10) {
	using DistMap = std::vector<std::vector<u32>>;

	constexpr DistMap BuildDistMap(const std::vector<std::string>& lines, const std::vector<RowCol>& shelters, RowCol limits) {
		constexpr u32 unreachable = std::numeric_limits<u32>::max();
		DistMap result(lines.size(), std::vector<u32>(lines[0].size(), unreachable));

		std::vector<RowCol> q;
		for(const auto& shelter : shelters) {
			result[shelter.Row][shelter.Col] = 0;
			q.push_back(shelter);
		}

		for(size_t i = 0; i < q.size(); i++) {
			auto current = q[i];
			auto nextDist = result[current.Row][current.Col] + 1;
			for (const auto& next : GetDirectNeighbors(current, limits)) {
				auto& distance = result[next.Row][next.Col];
				if(lines[next.Row][next.Col] == '#' || distance != unreachable) continue;
				distance = nextDist;
				q.push_back(next);
			}
		}

		return result;
	}

	constexpr std::vector<RowCol> GetPositions(const std::vector<std::string>& lines, char c, RowCol limits) {
		std::vector<RowCol> result;

		for (size_t row = 0; row < limits.Row; row++) {
			for (size_t col = 0; col < limits.Col; col++) {
				if (lines[row][col] == c) {
					result.emplace_back(row, col);
				}
			}
		}

		return result;
	}

	constexpr u32 SolveMap(const std::vector<std::string>& lines) {
		auto limits = GetLimits<RowCol>(lines);
		auto robots = GetPositions(lines, '@', limits);
		auto shelters = GetPositions(lines, 'S', limits);
		auto distMap = BuildDistMap(lines, shelters, limits);
		u32 total = 0;
		for(const auto& robot : robots) {
			total += distMap[robot.Row][robot.Col];
		}
		
		return total;
	}

	constexpr size_t SolveMapSimul(const std::vector<std::string>& lines) {
		auto limits = GetLimits<RowCol>(lines);
		auto robots = GetPositions(lines, '@', limits);
		auto shelters = GetPositions(lines, 'S', limits);
		auto distMap = BuildDistMap(lines, shelters, limits);

		auto hFunc = [&](const State& state) {
			u32 result = 0;
			for (const auto& robot : state.Robots) {
				result = std::max(result, distMap[robot.Row][robot.Col]);
			}
			return result;
		};

		auto nFunc = [&](const State& state) {
			auto dirs = std::array<std::pair<int, int>, 4>{{{1, 0}, {-1, 0}, {0, 1}, {0, -1}}};
			auto canMove = [&](const RowCol& rc) {
				auto c = lines[rc.Row][rc.Col];
				return c == '.' || c == 'S' || c == '@';
			};

			std::vector<State> steps;
			for(auto [dx, dy] : dirs) {
				State nextState = state;
				for(size_t i = 0;i < state.Robots.size(); i++) {
					auto robot = state.Robots[i];
					robot.Row += dx;
					robot.Col += dy;
					if (canMove(robot)) {
						nextState.Robots[i] = robot;
					}
				}
				steps.push_back(nextState);
			}
			return steps;
		};

		auto params = AStar::Params {
			.Start = State{robots},
			.End = State{shelters},
			.Heuristic = hFunc,
			.Neighbor = nFunc
		};

#if DEBUG
		size_t peakSize = 0;
		auto result = AStar::PathCost<200'000, true>(params, &peakSize);
		LOG_VAL("Peak Size: " + Constexpr::ToString(peakSize));
		if (!result) throw "No path found";
		return *result;
#else
		auto result = AStar::PathCost<200'000>(params);
		if (!result) throw "No path found";
		return *result;
#endif

	}

	constexpr u64 Solve(const std::vector<std::string>& lines, bool part2) {
		auto groups = SplitInputIntoGroups(lines);

		u64 result = 1;
		for (const auto& group : groups) {
			result *= part2 ? SolveMapSimul(group) : SolveMap(group);
		}

		return result;
	}

	PART(1) {
		return Solve(lines, false);
	}
	PART(2) {
		return Solve(lines, true);
	}

	TEST(1) {
		auto input = std::vector<std::string> {
			"###################",
			"#@#...#@....#@....#",
			"#.#.#.#.###.#.#####",
			"#...#.#.#.#.#.#...#",
			"#.#####.#.#.#.#.#.#",
			"#....S#...#S#...#S#",
			"###################",
			"",
			"#########################",
			"#@..#.#@....#@..#.#@....#",
			"#.###.#.#####.#.#.#####.#",
			"#.....#.#...#.#.#.#.#...#",
			"#####.#.#.###.###.#.#.###",
			"#....S#....S#....S#....S#",
			"#########################",
			"",
			"#########################",
			"#@..#...#@....#.#@......#",
			"#.#.#.#.#.#####.#.#.#####",
			"#.#...#.#.#.....#.#.....#",
			"#.#######.#.###.#.#####.#",
			"#...#...#.#...#.#.#...#.#",
			"#.#.#.###.###.#.#.###.#.#",
			"#.#....S#.....#S#...#..S#",
			"#########################"
		};
		if(Solve(input, false) != 48384) return false;
		return Solve(input, true) == 11424; //21 * 16 * 34;
	}
}