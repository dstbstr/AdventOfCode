#include "Common.h"
#include "Core/Algorithms/AStar.h"

namespace Year2026Day10 {
	struct State {
		std::vector<RowCol> Robots;
		//std::vector<RowCol> Shelters;

		constexpr bool operator==(const State& other) const {
			return Robots == other.Robots;
		}
		//constexpr bool operator<(const State& other) const {
		//	u64 lhs = 0, rhs = 0;
		//	for (size_t i = 0; i < Robots.size(); i++) {
		//		lhs = std::max(lhs, MDistance(Robots[i], Shelters[i]));
		//		rhs = std::max(rhs, MDistance(other.Robots[i], other.Shelters[i]));
		//		//lhs += MDistance(Robots[i], Shelters[i]);
		//		//rhs += MDistance(other.Robots[i], other.Shelters[i]);
		//	}
		//	return lhs < rhs;
		//	//return Robots < other.Robots;
		//}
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

	constexpr u64 FindShortestPath(const std::vector<std::string>& lines, RowCol start, RowCol end) {
		auto limits = GetLimits<RowCol>(lines);
		//auto robots = GetPositions(lines, '@', limits);
		//auto shelters = GetPositions(lines, 'S', limits);

		auto nFunc = [&](const RowCol& pos) {
			auto n = GetDirectNeighbors(pos, limits);
			std::erase_if(n, [&](const RowCol& rc) {
				auto c = lines[rc.Row][rc.Col];
				return c != '.' && c != 'S';
				});
			return n;
			};

		return AStarMin(start, end, nFunc).size() - 1;
	}

	constexpr u64 SolveMap(const std::vector<std::string>& lines) {
		auto limits = GetLimits<RowCol>(lines);
		auto robots = GetPositions(lines, '@', limits);
		auto shelters = GetPositions(lines, 'S', limits);
		
		/*
		auto nFunc = [&](const RowCol& pos) { 
			auto n = GetDirectNeighbors(pos, limits);
			std::erase_if(n, [&](const RowCol& rc) {
				auto c = lines[rc.Row][rc.Col];
				return c != '.' && c != 'S';
			});
			return n;
		};
		*/
		u64 total = 0;
		for (size_t i = 0; i < robots.size(); i++) {
			auto robot = robots[i];
			auto shelter = shelters[i];
			total += FindShortestPath(lines, robot, shelter);
			//auto path = AStarMin(robot, shelter, nFunc);
			//total += path.size() - 1;
		}
		return total;
	}

	constexpr u64 SolveMapSimul(const std::vector<std::string>& lines) {
		auto limits = GetLimits<RowCol>(lines);
		auto robots = GetPositions(lines, '@', limits);
		auto shelters = GetPositions(lines, 'S', limits);

		auto hFunc = [&](const State& state) {
			u64 result = 0;
			for (size_t i = 0; i < state.Robots.size(); i++) {
				auto robot = state.Robots[i];
				auto shelter = shelters[i];
				result = std::max(result, MDistance(robot, shelter));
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
				size_t moves = 0;
				State nextState = state;
				for(size_t i = 0; i < state.Robots.size(); i++) {
					auto robot = state.Robots[i];
					auto next = RowCol{ robot.Row + dx, robot.Col + dy };
					if(canMove(next)) {
						moves++;
						nextState.Robots[i] = next;
					}
				}
				if(moves > 0) {
					steps.push_back(nextState);
				}
			}
			return steps;
		};

		auto doneFunc = [&](const State& state) {
			for (size_t i = 0; i < state.Robots.size(); i++) {
				if (state.Robots[i] != shelters[i]) return false;
			}
			return true;
		};

		auto costFunc = [](const State&, const State&) {return 1; };
		auto moveFunc = [](State&, State&) {};
		State start{robots};

		auto path = AStarMin<State, true, 10'000'000>(start, costFunc, doneFunc, hFunc, nFunc, moveFunc);
		return path.size() - 1;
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
		return Solve(input, true) == 21 * 16 * 34;
	}
}