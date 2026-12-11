#include "Common.h"

SOLUTION(2026, 11) {

	struct Range {
		s64 Min{};
		s64 Max{};

		constexpr auto operator<=>(const Range& other) const = default;
		constexpr size_t Size() const {
			return Max - Min + 1;
		}

		static constexpr std::vector<Range> Merge(std::vector<Range> ranges) {
			std::sort(ranges.begin(), ranges.end(), [](const Range& a, const Range& b) { return a.Min < b.Min; });
			std::vector<Range> result;
			result.reserve(ranges.size());
			Range prev = ranges[0];
			for (size_t i = 1; i < ranges.size(); i++) {
				Range cur = ranges[i];
				if(cur.Min <= prev.Max + 1) {
					prev = { prev.Min, std::max(prev.Max, cur.Max) };
				}
				else {
					result.push_back(prev);
					prev = cur;
				}
			}

			result.push_back(prev);
			return result;
		}
	};

	struct Equation {
		s64 Val{};
		char Op{};
		char Cmp{};
		s64 CmpVal{};

		constexpr s64 Solve(s64 acc) const {
			if(CmpVal != 0) {
				if (Cmp == '<' && acc >= CmpVal) return acc;
				if (Cmp == '>' && acc <= CmpVal) return acc;
			}
			return Op == '+' ? acc + Val : Val - acc;
		}

		constexpr std::vector<Range> Reverse(const Range& output) const {
			Range applied = Op == '+' ? Range{output.Min - Val, output.Max - Val} : Range{ Val - output.Max, Val - output.Min };
			if (CmpVal == 0) return { applied };

			std::vector<Range> result;
			if(Cmp == '<') {
				if(applied.Min < CmpVal) {
					applied.Max = std::min(applied.Max, CmpVal - 1);
					result.push_back(applied);
				}
				if(output.Max >= CmpVal) {
					result.push_back({ std::max(output.Min, CmpVal), output.Max });
				}
			} else {
				if (applied.Max > CmpVal) {
					applied.Min = std::max(applied.Min, CmpVal + 1);
					result.push_back(applied);
				}
				if(output.Min <= CmpVal) {
					result.push_back({output.Min, std::min(output.Max, CmpVal)});
				}
			}

			return result;
		}
	};

	constexpr Equation ParseEquation(std::string_view line) {
		auto s = line.substr(5);
		auto split = Constexpr::Split(s, " ");
		Equation eq;
		eq.Op = split[1][0];
		eq.Op == '+' ? Constexpr::ParseNumber(split[2], eq.Val) : Constexpr::ParseNumber(split[0], eq.Val);
		if (split.size() > 3) {
			eq.Cmp = split[5][0];
			Constexpr::ParseNumber(split[6], eq.CmpVal);
		}
		return eq;
	}

	static_assert(ParseEquation("acc = acc + 48 if acc < 460").Val == 48);
	static_assert(ParseEquation("acc = acc + 48 if acc < 460").Op == '+');
	static_assert(ParseEquation("acc = acc + 48 if acc < 460").Cmp == '<');
	static_assert(ParseEquation("acc = acc + 48 if acc < 460").CmpVal == 460);
	static_assert(ParseEquation("acc = acc + 48 if acc < 460").Solve(2026) == 2026);

	static_assert(ParseEquation("acc = acc + -3").Val == -3);
	static_assert(ParseEquation("acc = acc + -3").Op == '+');
	static_assert(ParseEquation("acc = acc + -3").CmpVal == 0);
	static_assert(ParseEquation("acc = acc + -3").Solve(11) == 8);

	constexpr s64 Apply(s64 acc, std::string_view line) {
		auto s = line.substr(5);
		auto split = Constexpr::Split(s, " ");
		auto op = split[1];
		auto lhs = split[0];
		auto rhs = split[2];
		if(split.size() > 3) {
			auto cond = split[5];
			auto cmp = split[6];

			s64 cmpVal;
			Constexpr::ParseNumber(cmp, cmpVal);
			if(cond == "<" && acc >= cmpVal) return acc;
			if (cond == ">" && acc <= cmpVal) return acc;
		}

		s64 lhsVal, rhsVal;
		if(lhs == "acc") lhsVal = acc;
		else Constexpr::ParseNumber(lhs, lhsVal);

		if (rhs == "acc") rhsVal = acc;
		else Constexpr::ParseNumber(rhs, rhsVal);

		return op == "+" ? lhsVal + rhsVal : lhsVal - rhsVal;
	}


	constexpr s64 Solve(const std::vector<std::string>& lines, bool forward) {
		std::vector<Equation> equations;
		equations.reserve(lines.size());
		for(const auto& line : lines) {
			equations.push_back(ParseEquation(line));
		}

		if(forward) {
			s64 acc = 2026;
			for (const auto& eq : equations) {
				acc = eq.Solve(acc);
			}
			return acc;
		} else {
			std::vector<Range> ranges;
			ranges.reserve(equations.size());
			ranges.push_back({2026, 2026});
			for (size_t i = equations.size(); i-- > 0;) {
				std::vector<Range> newRanges;
				newRanges.reserve(ranges.size() * 2);
				for(const auto& r : ranges) {
					auto rev = equations[i].Reverse(r);
					std::copy(rev.begin(), rev.end(), std::back_inserter(newRanges));
				}
				ranges = Range::Merge(newRanges);
			}

			s64 result = 0;
			for (const auto& r : ranges) {
				result += r.Size();
			}
			return result;
		}
	}

	PART(1) {
		return Solve(lines, true);
	}
	PART(2) {
		return Solve(lines, false);
	}

	TEST(1) {
		std::vector<std::string> input = {
			"acc = acc + 48 if acc < 460",
			"acc = 1538 - acc",
			"acc = 2109 - acc if acc > 1055",
			"acc = acc + 513",
			"acc = acc + -8 if acc > 1554",
			"acc = 3937 - acc",
			"acc = 4773 - acc if acc > 2385",
			"acc = acc + 1 if acc > 2380",
			"acc = 4765 - acc if acc < 2382",
			"acc = acc + -1 if acc < 2384",
			"acc = 4769 - acc if acc < 2385",
			"acc = acc + -359"
		};

		if (Solve(input, true) != 3545) return false;
		return Solve(input, false) == 40;
	}
}