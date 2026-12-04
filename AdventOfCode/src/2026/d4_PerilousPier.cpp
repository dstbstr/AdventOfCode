#include "Common.h"

SOLUTION(2026, 4) {
	constexpr size_t FindPeriod(std::string_view line) {
		for(size_t period = 1; period < line.size(); period++) {
			bool valid = true;
			for(size_t start = 0; start < period; start++) {
				char c = line[start];
				for(size_t i = start; i < line.size(); i += period) {
					if (c == '?') c = line[i];
					else if (line[i] == '?') continue;
					else if (c != line[i]) {
						valid = false;
						break;
					}
				}
				if(!valid) break;
			}
			if(valid) return period;
		}
		return line.size();
	}

	static_assert(FindPeriod("rgbrgbrgbr") == 3);
	static_assert(FindPeriod("?rv") == 2);
	static_assert(FindPeriod("o??v???y") == 5);
	static_assert(FindPeriod("??bg?v??") == 4);
	static_assert(FindPeriod("??b?????") == 1);
	static_assert(FindPeriod("???") == 1);

	constexpr size_t Solve(const std::vector<std::string>&lines) {
		size_t result = 0;
		for(const auto& line : lines) {
			result += FindPeriod(line);
		}
		return result;
	}

	PART(1) {
		return Solve(lines);
	}
	PART(2) {
		auto str = std::string{};
		str.reserve(lines.size() * 8);
		for (const auto& line : lines) {
			str.append(line);
		}

		return FindPeriod(str);
	}
}