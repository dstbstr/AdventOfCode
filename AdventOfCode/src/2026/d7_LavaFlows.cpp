#include "Common.h"
#include "Core/Algorithms/GaussianElimination.h"

SOLUTION(2026, 7) {
	namespace G = Constexpr::Gaussian;

	constexpr auto Epsilon = 1e-6;

	using VMap = Constexpr::Map<std::string, size_t, 2'000>;


	constexpr std::optional<Vec2<s32>> FindVariable(const G::Result& result, const VMap& vMap, const std::string& target) {
		auto targetCol = vMap.at(target);
		for(size_t i = 0; i < result.PivotColumns.size(); i++) {
			if(result.PivotColumns[i] == targetCol) {
				auto row = result.ResultTable[i];
				auto coef = row[targetCol];
				auto x = Constexpr::Round<s32>(row[vMap.size()] / coef);
				auto y = Constexpr::Round<s32>(row[vMap.size() + 1] / coef);
				if (x.has_value() && y.has_value()) {
					return Vec2<s32>{ x.value(), y.value() };
				}
			}
		}
		return std::nullopt;
	}

	/*
A is at 10606,13707
B is +17,-161 from A
SHOVEL is between F and C
*/

	constexpr VMap MakeVariableMap(const std::vector<std::string>& lines) {
		size_t index = 0;
		VMap result{};

		auto addVariable = [&](std::string_view var) {
			auto s = std::string(var);
			if (!result.contains(s)) {
				result[s] = index++;
			}
		};

		for(const auto& line : lines) {
			auto split = Constexpr::Split(line, " ");
			addVariable(split[0]);
			if(split.size() == 6) {
				addVariable(split[3]);
				addVariable(split[5]);
			} else if(split.size() == 5) {
				addVariable(split[4]);
			}
		}

		return result;
	}

	constexpr void ParseLine(const std::string& line, std::vector<double>& row, const VMap& vMap) {		
		auto split = Constexpr::Split(line, " ");
		auto a = vMap.at(std::string(split[0]));
		row[a] += 1.0;
		auto& o1 = row[vMap.size()];
		auto& o2 = row[vMap.size() + 1];

		if (split[2] == "at") {
			auto posSplit = Constexpr::Split(split[3], ",");

			o1 = Constexpr::ParseNumber<f64>(posSplit[0]);
			o2 = Constexpr::ParseNumber<f64>(posSplit[1]);
		}
		else if (split[2] == "between") {
			row[a] += 1.0;
			auto& b = row[vMap.at(std::string(split[3]))];
			auto& c = row[vMap.at(std::string(split[5]))];

			b -= 1.0;
			c -= 1.0;
		}
		else {
			auto s2 = Constexpr::Split(split[2], ",");
			o1 = Constexpr::ParseNumber<f64>(s2[0]);
			o2 = Constexpr::ParseNumber<f64>(s2[1]);
			row[vMap.at(std::string(split[4]))] -= 1.0;
		}

	}


	constexpr std::string Solve(const std::vector<std::string>& lines, const std::string& target) {
		auto vMap = MakeVariableMap(lines);
		G::Table table(lines.size(), std::vector<double>(vMap.size() + 2, 0.0));
		for (size_t row = 0; row < lines.size(); row++) {
			ParseLine(lines[row], table[row], vMap);
		}

		auto result = G::Solve(std::move(table), vMap.size(), Epsilon);
		if (result.Type == G::Outcome::Error) {
			return result.ErrorMessage.value_or("Unknown Error");
		}
		if (result.Type == G::Outcome::Inconsistent) {
			return "Inconsistent";
		}

		auto coord = FindVariable(result, vMap, target);
		if(coord.has_value()) {
			return Constexpr::ToString(coord.value());
		}
		else {
			return "Unknown";
		}
	}

	PART(1) {
		return Solve(lines, "SHOVEL");
	}
	PART(2) {
		return Solve(lines, "X");
	}

	TEST(1) {
		return Solve({
		"A is at 10606,13707",
		"B is +17,-161 from A",
		"C is -91,+60 from D",
		"E is at 10379,13888",
		"G is +0,-0 from H",
		"SHOVEL is between F and C",
		"F is at 9960,13817",
		"D is between E and B"
		}, "SHOVEL") == Constexpr::ToString(Vec2<s32>(10185, 13797));
	}
}
