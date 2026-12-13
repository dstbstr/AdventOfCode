#include "Common.h"
#include "Core/Algorithms/AStar2.h"

namespace Year2026Day12 {
	enum Dir { Up, Down, Left, Right};
	struct State {
		RowCol Pos;
		Dir Entry;
		bool Finished = false;

		constexpr bool operator==(const State&) const = default;
	};
}

namespace Constexpr {
	template<>
	struct Hasher<Year2026Day12::State> {
		constexpr size_t operator()(const Year2026Day12::State& state) const {
			return std::hash<RowCol>{}(state.Pos) ^ std::hash<int>{}(static_cast<int>(state.Entry)) ^ std::hash<bool>{}(state.Finished);
		}
	};
}


SOLUTION(2026, 12) {
	constexpr std::array<Dir, 4> Opposite{Down, Up, Right, Left};

	constexpr size_t Unreachable = static_cast<size_t>(-1);
	using ExitDistances = std::array<std::array<size_t, 4>, 4>;
	using Layer = Constexpr::BigMap<char, ExitDistances, 100>;

	struct Room {
		std::vector<std::string> Mundane;
		std::vector<std::string> Recursive;
		std::array<std::array<size_t, 4>, 4> Distances{};
	};

	using Map = Constexpr::BigMap<char, Room, 75>;

	constexpr Map ParseRooms(const std::vector<std::string>& lines) {
		Map map;
		size_t i = 0;
		while(i < lines.size()) {
			Room room{};
			auto id = lines[i][6];
			i += 2;
			while(i < lines.size() && !lines[i].empty()) {
				room.Recursive.push_back(lines[i]);
				i++;
			}
			i++;
			while(i < lines.size() && !lines[i].empty()) {
				room.Mundane.push_back(lines[i]);
				i++;
			}
			map[id] = room;
			i += 2;
		}

		return map;
	}

	constexpr ExitDistances ComputeRoomDistances(const Room& room, const Layer& prev) {
		auto size = room.Mundane[0].size();
		auto mid = size / 2;
		auto limits = RowCol{size - 1, size - 1};
		auto exits = std::array<RowCol, 4>{
			RowCol{0, mid},
			RowCol{size - 1, mid},
			RowCol{mid, 0},
			RowCol{mid, size - 1}
		};

		ExitDistances distances{};

		for(size_t i = 0; i < exits.size(); i++) {
			for(size_t j = i + 1; j < exits.size(); j++) {
				auto hFunc = [&](const State& state) {
					return MDistance(state.Pos, exits[j]);
				};
				auto nFunc = [&](const State& state) {
					auto n = GetDirectNeighbors(state.Pos, limits);
					std::vector<State> result;
					for(auto& neighborPos : n) {
						auto departure = 
							neighborPos.Row < state.Pos.Row ? Up :
							neighborPos.Row > state.Pos.Row ? Down :
							neighborPos.Col < state.Pos.Col ? Left :
							Right;
						
						auto id = room.Recursive[state.Pos.Row][state.Pos.Col];
						auto cost = prev.at(id)[state.Entry][departure];
						if(cost != Unreachable) {
							result.push_back(State{neighborPos, Opposite[departure]});
						}
					}
					if(state.Pos == exits[j]) {
						auto id = room.Recursive[state.Pos.Row][state.Pos.Col];
						if(prev.at(id)[state.Entry][j] != Unreachable) {
							result.push_back(State{state.Pos, state.Entry, true});
						}
					}

					return result;
				};

				auto costFn = [&](const State& from, const State& to) {
					auto id = room.Recursive[from.Pos.Row][from.Pos.Col];
					if(to.Finished) {
						return prev.at(id)[from.Entry][j];
					}

					auto departure = Opposite[to.Entry];
					return prev.at(id)[from.Entry][departure] + 1;
				};

				auto doneFn = [&](const State& current, const State&) {
					return current.Finished;
				};

				auto params = AStar::Params {
					.Start = State{exits[i], static_cast<Dir>(i)},
					.End = State{exits[j], static_cast<Dir>(j)},
					.Cost = costFn,
					.Done = doneFn,
					.Heuristic = hFunc,
					.Neighbor = nFunc
				};

				auto result = AStar::PathCost<1'000>(params);
				distances[i][j] = result.value_or(Unreachable);
				distances[j][i] = distances[i][j];
			}
		}

		return distances;
	}

	constexpr Layer InitialLayer(const Map& map) {
		Layer layer;
		for(auto id : map.GetKeys()) {
			const auto& room = map.at(id);
			
			auto size = room.Mundane[0].size();
			auto mid = size / 2;
			auto limits = RowCol{size - 1, size - 1};
			auto exits = std::array<RowCol, 4>{
				RowCol{0, mid},
				RowCol{size - 1, mid},
				RowCol{mid, 0},
				RowCol{mid, size - 1}
			};

			auto nFunc = [&](const RowCol& pos) {
				auto n = GetDirectNeighbors(pos, limits);
				std::vector<RowCol> result;
				for(auto& neighborPos : n) {
					if(room.Mundane[neighborPos.Row][neighborPos.Col] == '#') continue;
					result.push_back(neighborPos);
				}
				return result;
			};
			
			for(size_t i = 0; i < exits.size(); i++) {
				for(size_t j = i + 1; j < exits.size(); j++) {
					auto hFunc = [&](const RowCol& pos) { return MDistance(pos, exits[j]); };

					auto params = AStar::Params {
						.Start = exits[i],
						.End = exits[j],
						.Heuristic = hFunc,
						.Neighbor = nFunc
					};

					auto result = AStar::PathCost<1'000>(params);
					layer[id][i][j] = result.value_or(Unreachable);
					layer[id][j][i] = layer[id][i][j];
				}
			}
		}

		return layer;
	}

	constexpr size_t Solve(const std::vector<std::string>& lines) {
		auto map = ParseRooms(lines);
		auto layer = InitialLayer(map);
		
		for(size_t i = 0; i < 9; i++) {
		Layer next;
			for(auto id : map.GetKeys()) {
				auto& room = map.at(id);
				next[id] = ComputeRoomDistances(room, layer);
			}
			layer = std::move(next);
		}

		return layer.at('T')[Left][Right];
		// return map.size();
	}

	PART(1) {
		return Solve(lines);
	}

	TEST(1) {
		std::vector<std::string> input = {
			"Room \"T\":",
			"",
			"92tt9",
			"2929t",
			"TTt2T",
			"ttt29",
			"99t9t",
			"",
			"##.##",
			"##..#",
			"..#..",
			"#...#",
			"##.##",
		};

		auto rooms = ParseRooms(input);
		const auto& room = rooms['T'];
		if(room.Recursive.size() != 5) return false;
		if(room.Mundane.size() != 5) return false;

		return true;
	}

	TEST(2) {
		std::vector<std::string> input = {
			"Room \"T\":",
			"",
			"92tt9",
			"2929t",
			"TTt2T",
			"ttt29",
			"99t9t",
			"",
			"##.##",
			"##..#",
			"..#..",
			"#...#",
			"##.##",
			"",
			"",
			"Room \"t\":",
			"",
			"t9tt9",
			"9t2tt",
			"t9t9t",
			"tt22t",
			"9tt29",
			"",
			"##.##",
			"##..#",
			"..#..",
			"#..##",
			"##.##",
			"",
			"",
			"Room \"9\":",
			"",
			"92229",
			"ttt9t",
			"t2ttt",
			"t9t29",
			"9tt9t",
			"",
			"##.##",
			"###.#",
			"..#..",
			"#.###",
			"##.##",
			"",
			"",
			"Room \"2\":",
			"",
			"92299",
			"222t2",
			"222t2",
			"9t222",
			"29229",
			"",
			"##.##",
			"#..##",
			"..#..",
			"##..#",
			"##.##"
		};

		return Solve(input) == 19472200;
		// return Solve(input) == 40;
	}
}