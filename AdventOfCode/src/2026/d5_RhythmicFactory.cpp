#include "Common.h"

SOLUTION(2026, 5) {
	constexpr u32 ToOct(u32 n) {
		//if (n > 587'202'559) throw "Number too large to convert to octal";

		u32 result = 0;
		u32 place = 1;
		while(n > 0) {
			result += (n % 8) * place;
			n /= 8;

			if(n > 0) place *= 10;
		}

		return result;
	}

	static_assert(ToOct(8) == 10);
	static_assert(ToOct(123) == 173);
	static_assert(ToOct(173) == 255);

	constexpr u32 Backspace(u32 n) {
		if(n < 10) return 0;
		return n / 10;
	}

	static_assert(Backspace(123) == 12);
	static_assert(Backspace(12) == 1);
	static_assert(Backspace(1) == 0);

	constexpr u32 Change2(u32 n, const std::string& from, const std::string& to) {
		auto str = Constexpr::ToString(n);
		Constexpr::ReplaceAll(str, from, to);
		u32 val;
		Constexpr::ParseNumber(str, val);
		return val;
	}

	constexpr u32 Change(u32 n, char from, char to) {
		//if (from < '0' || from > '9' || to < '0' || to > '9') throw "Invalid digit";

		u32 result = 0;
		u32 place = 1;

		auto dFrom = static_cast<u32>(from - '0');
		auto dTo = static_cast<u32>(to - '0');
		do {
			auto digit = n % 10;
			if(digit == dFrom) {
				digit = dTo;
			}
			result += digit * place;
			n /= 10;
			place *= 10;
		} while (n > 0);

		return result;
	}

	static_assert(Change(101, '1', '8') == 808);
	static_assert(Change(0, '0', '8') == 8);

	constexpr u32 Append(u32 n, u32 digit) {
		return n * 10 + digit;
	}

	static_assert(Append(0, 3) == 3);
	static_assert(Append(3, 3) == 33);

	enum struct Op {
		Append,
		Mul,
		Div,
		Chg,
		Oct,
		Bksp
	};

	constexpr auto MakeOperation(Op op, u32 value = 0, char from = '0', char to = '0') {
		if (op == Op::Div && value == 0) throw "Division by zero";

		return [op, value, from, to](u32 n) -> u32 {
			switch (op) {
			case Op::Append: return Append(n, value);
			case Op::Mul: return n * value;
			case Op::Div: return n / value;
			case Op::Chg: return Change(n, from, to);
			case Op::Oct: return ToOct(n);
			case Op::Bksp: return Backspace(n);
			default: throw "Unknown operation";
			}
		};
	}

	constexpr auto MakeOperations(std::string_view line) {
		std::vector<decltype(MakeOperation(Op::Append))> operations;
		auto split = Constexpr::Split(line, " ");
		for (const auto& s : split) {
			switch (s[1]) {
			case '*': operations.push_back(MakeOperation(Op::Mul, s[2] - '0')); break;
			case '/': operations.push_back(MakeOperation(Op::Div, s[2] - '0')); break;
			case 'o': operations.push_back(MakeOperation(Op::Oct)); break;
			case 'b': operations.push_back(MakeOperation(Op::Bksp)); break;
			default:
				if (s.size() > 3) {
					operations.push_back(MakeOperation(Op::Chg, 0, s[1], s[4]));
				}
				else {
					operations.push_back(MakeOperation(Op::Append, s[1] - '0'));
				}
				break;
			}
		}
		return operations;
	}

	static_assert(MakeOperations("[9] [*9] [/2] [1->9] [oct] [bksp]").size() == 6);
	static_assert(MakeOperations("[1->9]")[0](81) == 89);

	constexpr u32 Solve(std::string_view line, bool part1) {
		std::array<bool, 10'000> seen{};
		auto operations = MakeOperations(line);
		std::vector<u32> q{};
		q.reserve(10'000);
		q.emplace_back(0);
		seen[0] = true;
		size_t head = 0;
		size_t depth = 0;
		u32 result = 0;

		while(head < q.size() && (!part1 || depth < 3)) {
			auto end = q.size();

			while(head < end) {
				auto v = q[head++];
				for (auto& op : operations) {
					auto next = op(v);
					if (next > 9999 || seen[next]) continue;

					seen[next] = true;
					result += next;
					q.push_back(next);
				}
			}
			depth++;
		}

		return result;
	}

	PART(1) {
		return Solve(lines[0], true);
	}

	PART(2) {
		return Solve(lines[0], false);
	}


	static_assert(Solve("[9] [*9] [/2] [1->9] [oct] [bksp]", true) == 4268);
	//static_assert(Solve("[9] [*9] [/2] [1->9] [oct] [bksp]", false) == 35'332'647);
}