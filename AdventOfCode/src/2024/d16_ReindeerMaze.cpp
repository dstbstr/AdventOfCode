#include "Common.h"
#include "Facing.h"
#include "Core/Algorithms/AStar.h"

namespace Year2024Day16 {
	struct State {
		RowCol Pos{};
		Facing Dir{};
		u64 Cost{ 0 };

		constexpr bool operator==(const State& other) const {
			return Pos == other.Pos && Dir == other.Dir;
		}
		constexpr bool operator<(const State& other) const {
			return Cost < other.Cost;
		}
	};
}
namespace Constexpr {
	template<>
	struct Hasher<Year2024Day16::State> {
		constexpr size_t operator()(const Year2024Day16::State& state) const {
			return Hasher<RowCol>()(state.Pos);
		}
	};
}
SOLUTION(2024, 16) {
	constexpr std::pair<RowCol, RowCol> FindStartEnd(const std::vector<std::string>& lines) {
		return { {lines.size() - 2, 1}, {1, lines[0].size() - 2} };
	}

	struct Path {
		std::vector<RowCol> Positions;
		u64 Cost{ 0 };
	};

	constexpr std::vector<State> GetNextSteps(const std::vector<std::string>& lines, const State& state) {
		auto forward = state.Pos;
		auto left = state.Pos;
		auto right = state.Pos;
		Move(forward, state.Dir);
		Move(left, TurnLeft(state.Dir));
		Move(right, TurnRight(state.Dir));

		auto nextC = [&](const RowCol& pos) { return lines[pos.Row][pos.Col]; };
		auto forwardC = nextC(forward);
		auto leftC = nextC(left);
		auto rightC = nextC(right);

		std::vector<State> result;
		if (forwardC != '#') result.push_back({ forward, state.Dir, state.Cost + 1 });
		if (leftC != '#') result.push_back({ left, TurnLeft(state.Dir), state.Cost + 1001 });
		if (rightC != '#') result.push_back({ right, TurnRight(state.Dir), state.Cost + 1001 });

		return result;
	}

	constexpr std::vector<State> FindShortestPath(const std::vector<std::string>& map, State start, RowCol end) {
		auto params = AStar::Params{
			.Start = start,
			.End = State{ end, Facing::Right, 0 },
			.Cost = [](const State& from, const State& to) { return from.Dir == to.Dir ? 1u : 1001u; },
			.Done = [&](const State& s, const State& ) { return s.Pos == end; },
			.Heuristic = [&](const State& s) { return MDistance(s.Pos, end); },
			.Neighbor = [&](const State& state) { return GetNextSteps(map, state); }
		};
		return AStar::Path<200'00>(params).value_or({}).Path;
	}

	PART(1) {
		auto [start, end] = FindStartEnd(lines);
		State state{ start, Facing::Right, 0 };
		auto path = FindShortestPath(lines, state, end);
		return path.back().Cost;
	}

	constexpr size_t SolvePart2(const std::vector<std::string>& lines) {
		auto [start, end] = FindStartEnd(lines);
		auto bestPath = FindShortestPath(lines, State{ start, Facing::Right, 0 }, end);

		Constexpr::Set<RowCol, 5'000> unique;
		for (const auto& state : bestPath) {
			unique.insert(state.Pos);
		}
		auto bestCost = bestPath.back().Cost;

		for (const auto& state : bestPath) {
			auto steps = GetNextSteps(lines, state);
			for (const auto& step : steps) {
				if (!unique.contains(step.Pos)) {
					auto path = FindShortestPath(lines, step, end);
					if (!path.empty() && path.back().Cost == bestCost) {
						for (const auto& state2 : path) {
							unique.insert(state2.Pos);
						}
					}
				}
			}
		}

		return unique.size();
	}

	PART(2) {
		return SolvePart2(lines);
	}

	/*
	constexpr size_t SolvePart3(const std::vector<std::string>& lines) {
		auto [start, end] = FindStartEnd(lines);
		auto bestPath = FindShortestPath(lines, State{ start, Facing::Right, 0 }, end);

		// for each position, keep the min cost to get to the end
		size_t posCount = lines.size() * lines[0].size();
		std::vector<u64> costs(posCount, std::numeric_limits<u64>::max());

		// maybe have 2 queues, one from the start, one from the end
		// adding their values together is the total cost
		std::vector<State> startQ;
		std::vector<State> endQ;
		startQ.push_back({ start, Facing::Right, 0 });
		endQ.push_back({ end, Facing::Right, 0 });
		endQ.push_back({ end, Facing::Up, 0 });
	}
	*/

	TEST(1) {
		std::vector<std::string> lines = {
			"###############",
			"#.......#....E#",
			"#.#.###.#.###.#",
			"#.....#.#...#.#",
			"#.###.#####.#.#",
			"#.#.#.......#.#",
			"#.#.#####.###.#",
			"#...........#.#",
			"###.#.#####.#.#",
			"#...#.....#.#.#",
			"#.#.#.###.#.#.#",
			"#.....#...#.#.#",
			"#.###.#.#.#.#.#",
			"#S..#.....#...#",
			"###############"
		};

		return std::get<u64>(Part1(lines)) == 7036 &&
		SolvePart2(lines) == 45;
	}

	TEST(2) {
		std::vector<std::string> lines = {
			"#################",
			"#...#...#...#..E#",
			"#.#.#.#.#.#.#.#.#",
			"#.#.#.#...#...#.#",
			"#.#.#.#.###.#.#.#",
			"#...#.#.#.....#.#",
			"#.#.#.#.#.#####.#",
			"#.#...#.#.#.....#",
			"#.#.#####.#.###.#",
			"#.#.#.......#...#",
			"#.#.###.#####.###",
			"#.#.#...#.....#.#",
			"#.#.#.#####.###.#",
			"#.#.#.........#.#",
			"#.#.#.#########.#",
			"#S#.............#",
			"#################"
		};

		return std::get<u64>(Part1(lines)) == 11048 && SolvePart2(lines) == 64;
	}
}