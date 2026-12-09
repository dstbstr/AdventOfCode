#include "Common.h"

SOLUTION(2026, 9) {
	enum Dir {
		Up = 1 << 0,
		Down = 1 << 1,
		Left = 1 << 2,
		Right = 1 << 3
	};

	constexpr int GetDir(char c) {
		switch (c) {
			case '|': return Up | Down;
			case '-': return Left | Right;
			case 'F': return Down | Right;
			case '7': return Down | Left;
			case 'L': return Up | Right;
			case 'J': return Up | Left;
			case '#': return 0;
			default: throw "Invalid character";
		}
	}

	constexpr bool Compatible(int candidate, char neighbor, int from, int to) {
		if(neighbor == '.') return true;
		return bool(candidate & to) == bool(GetDir(neighbor) & from);
	}

	constexpr std::vector<char> GetAvailable(const std::vector<std::string>& grid, size_t row, size_t col, RowCol limits) {
		constexpr auto all = std::array{ '|', '-', 'F', '7', 'L', 'J' };

		auto left = col == 0 ? '#' : grid[row][col - 1];
		auto right = col == limits.Col ? '#' : grid[row][col + 1];
		auto up = row == 0 ? '#' : grid[row - 1][col];
		auto down = row == limits.Row ? '#' : grid[row + 1][col];

		std::vector<char> possible;
		for (auto candidate : all) {
			auto mask = GetDir(candidate);
			if (Compatible(mask, left, Right, Left) &&
				Compatible(mask, right, Left, Right) &&
				Compatible(mask, up, Down, Up) &&
				Compatible(mask, down, Up, Down)) {
				possible.push_back(candidate);
			}
		}

		return possible;
	}

	constexpr std::vector<std::string> ResolveBoard(const std::vector<std::string>& input) {
		auto grid = input;
		auto limits = GetLimits<RowCol>(grid);

		grid[0][0] = 'F';
		grid[0][limits.Col] = '7';
		grid[limits.Row][0] = 'L';
		grid[limits.Row][limits.Col] = 'J';
	
		size_t changes = 1;
		while(changes > 0) {
			changes = 0;
			for(size_t row = 0; row <= limits.Row; row++) {
				for(size_t col = 0; col <= limits.Col; col++) {
					auto c = grid[row][col];
					if(c != '.') continue;
					
					auto possible = GetAvailable(grid, row, col, limits);
					if (possible.size() == 1) {
						grid[row][col] = possible[0];
						changes++;
					}
				}
			}
		}
		return grid;
	}

	constexpr size_t GetLoopLength(const std::vector<std::string>& board, RowCol pos, RowCol limits) {
		size_t count = 0;
		auto current = pos;
		auto mask = GetDir(board[pos.Row][pos.Col]);
		int incoming = 0;
		int outgoing = 0;
		for (int dir : { Up, Down, Left, Right }) {
			if (mask & dir) {
				outgoing = dir;
				break;
			}
		}

		do {
			switch (outgoing) {
				case Up: current.Row--; incoming = Down; break;
				case Down: current.Row++; incoming = Up; break;
				case Left: current.Col--; incoming = Right; break;
				case Right: current.Col++; incoming = Left; break;
			}
			if (current.Row < 0 || current.Row > limits.Row || current.Col < 0 || current.Col > limits.Col) return 1;
			auto to = board[current.Row][current.Col];
			if(to == '.') return 0;
			if (to == '#') return 1;

			mask = GetDir(to);
			if (!(mask & incoming)) return 1;
			outgoing = mask ^ incoming;
			count++;
		} while(current != pos);

		return count;
	}

	constexpr bool Recurse(std::vector<std::string>& board, RowCol limits, size_t pathLength, std::vector<RowCol>& spaces, size_t spaceIndex) {
		if (spaceIndex == spaces.size()) return true;
		size_t best = spaceIndex;
		std::vector<char> candidates;

		for(size_t i = spaceIndex; i < spaces.size(); i++) {
			auto rc = spaces[i];
			auto available = GetAvailable(board, rc.Row, rc.Col, limits);
			if(available.empty()) return false;
			if(i == spaceIndex || available.size() < candidates.size()) {
				best = i;
				candidates = available;
				if(available.size() == 1) break;
			}
		}

		std::swap(spaces[spaceIndex], spaces[best]);
		auto rc = spaces[spaceIndex];

		for(auto c : candidates) {
			board[rc.Row][rc.Col] = c;

			auto loopLen = GetLoopLength(board, rc, limits);
			if (loopLen > 0 && loopLen < pathLength) continue;

			if (Recurse(board, limits, pathLength, spaces, spaceIndex + 1)) return true;
		}

		std::swap(spaces[spaceIndex], spaces[best]);
		board[rc.Row][rc.Col] = '.';
		return false;
	}

	constexpr std::vector<std::string> FullyConnectBoard(const std::vector<std::string>& board) {
		auto grid = board;
		std::vector<RowCol> spaces;
		size_t pathLength = 0;
		for (size_t row = 0; row < grid.size(); row++) {
			for (size_t col = 0; col < grid[row].size(); col++) {
				if (grid[row][col] == '.') {
					spaces.push_back({ row, col });
				}
				pathLength += grid[row][col] != '#';
			}
		}

		Recurse(grid, GetLimits<RowCol>(grid), pathLength, spaces, 0);

		return grid;
	}

	constexpr u64 GetCost(char c) {
		switch(c) {
			case '|': return 2;
			case '-': return 3;
			case 'F': return 5;
			case '7': return 7;
			case 'L': return 11;
			case 'J': return 13;
			default: throw "Invalid character";
		}
	}

	constexpr u64 CalcCost(const std::vector<std::string>& board) {
		u64 result = 0;
		for(size_t row = 0; row < board.size(); row++) {
			for(size_t col = 0; col < board[row].size(); col++) {
				auto c = board[row][col];
				if(c == '.' || c == '#') continue;
				auto cost = GetCost(c);
				result += cost * (1 + row + (col * 1000));
			}
		}
		return result;
	}

	static_assert(CalcCost({
		"F-7#F7",
		"L.....",
		"F..JF.",
		"L..7..",
		"F.....",
		"L-J#LJ"
		}) == 290521);

	constexpr u64 Solve(const std::vector<std::string>& lines, bool full) {
		auto board = ResolveBoard(lines);
		if(full) {
			board = FullyConnectBoard(board);
		}
		return CalcCost(board);
	}

	PART(1) {
		return Solve(lines, false);
	}
	PART(2) {
		return Solve(lines, true);
	}

	TEST(1) {
		auto input = std::vector<std::string> {
			"...#..",
			"......",
			"F...F.",
			"L..7..",
			"......",
			"...#.."
		};

		return Solve(input, false) == 290521;
	}

	TEST(2) {
		auto input = std::vector<std::string> {
			"..........",
			".|.F..|...",
			"..|....-..",
			"...L.F-..J",
			"L...#...-.",
			".....-...|",
			"..7#L..|..",
			"|.........",
			"..||..-.-.",
			".........."
		};

		return Solve(input, false) == 1853455;
	}

	TEST(3) {
		auto input = std::vector<std::string>{
			"..........",
			".|.F..|...",
			"..|....-..",
			"...L.F-..J",
			"L...#...-.",
			".....-...|",
			"..7#L..|..",
			"|.........",
			"..||..-.-.",
			".........."
		};

		return Solve(input, true) == 2663193;
	}
}