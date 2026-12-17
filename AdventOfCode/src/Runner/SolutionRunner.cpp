#include "Runner/SolutionRunner.h"
#include "Common.h"

//#include "Core/Constexpr/ConstexprStrUtils.h"
#include "Core/Instrumentation/Logging.h"
#include "Core/Instrumentation/ScopedTimer.h"
#include "Core/Threading/Tasks.h"
#include "Core/Utilities/TimeUtils.h"

#include <chrono>
#include <format>
#include <future>
#include <iostream> // for progress bar
#include <string_view>

namespace {
    std::string MakeKey(size_t year, size_t day, size_t part, bool isTest) {
		return (isTest ? "Test_" : "") + Constexpr::ToString(year) + "_" + Constexpr::ToString(day) + "_" + Constexpr::ToString(part);
	}

    std::map<size_t, std::map<size_t, std::map<size_t, std::string>>> Results{};

    auto GatherTiming(std::map<std::string, std::chrono::microseconds>& timingData) {
        return [&](std::string_view key, std::chrono::microseconds elapsed) {
            timingData[std::string(key)] = elapsed;
        };
    };

	bool SortByProblem(const std::pair<std::string, std::chrono::microseconds>& lhs, const std::pair<std::string, std::chrono::microseconds>& rhs) {
		auto parseParts = [](const std::string& str) -> std::tuple<s32, s32, s32, bool> {
			auto parts = Constexpr::Split(str, "_");
			if (parts.size() == 3) {
				return {
					Constexpr::ParseNumber<s32>(parts[0]),
					Constexpr::ParseNumber<s32>(parts[1]),
					Constexpr::ParseNumber<s32>(parts[2]),
					false
				};
			}
			else {
				return {
					Constexpr::ParseNumber<s32>(parts[1]),
					Constexpr::ParseNumber<s32>(parts[2]),
					Constexpr::ParseNumber<s32>(parts[3]),
					true
				};
			}
			};
		auto [lhsYear, lhsDay, lhsPart, lhsTest] = parseParts(lhs.first);
		auto [rhsYear, rhsDay, rhsPart, rhsTest] = parseParts(rhs.first);

		if (lhsYear != rhsYear) return lhsYear < rhsYear;
		if (lhsDay != rhsDay) return lhsDay < rhsDay;
		if (lhsTest != rhsTest) return rhsTest;
		return lhsPart < rhsPart;
	}

	void LogTimingData(std::map<std::string, std::chrono::microseconds> timingData, SolutionRunner::SortBy sortBy, std::optional<std::function<bool(std::string_view, std::chrono::microseconds)>> timingFilter) {
		std::vector<std::pair<std::string, std::chrono::microseconds>> copy(timingData.begin(), timingData.end());
		if (sortBy == SolutionRunner::SortBy::RunTime) {
			std::sort(copy.begin(), copy.end(), [](auto lhs, auto rhs) { return rhs.second < lhs.second; });
		}
		else {
			std::sort(copy.begin(), copy.end(), SortByProblem);
		}

		if(timingFilter.has_value()) {
			copy.erase(std::remove_if(copy.begin(), copy.end(), [filter = timingFilter.value()](const auto& pair) { return !filter(pair.first, pair.second); }), copy.end());
		}
		for (const auto& [key, elapsed] : copy) {
			Log::Info(std::format("{}: {}", key, TimeUtils::DurationToString(elapsed)));
		}

		std::chrono::microseconds totalElapsed = std::accumulate(copy.begin(), copy.end(), std::chrono::microseconds(0), [](auto acc, auto pair) { return acc + pair.second; });
		Log::Info(std::format("\nTotal Compute Time: {}", TimeUtils::DurationToString(totalElapsed)));
	}

	void LogResults() {
		for (const auto& [year, days] : Results) {
			Log::Info(std::format("\n### {} ###", year));
			for (const auto& [day, parts] : days) {
				Log::Info(std::format("\nDay {}", day));
				for (const auto& [part, result] : parts) {
					if (result.empty()) continue;
					if(result.find('\n') != std::string::npos) Log::Info("");
					Log::Info(std::format("Part {}: {}", part, result));
				}
			}
		}
	}

	
	void WriteResults(const IFiles& files) {
		for(const auto& [year, days] : Results) {
			for(const auto& [day, parts] : days) {
				std::vector<std::string> answers{};
				for(const auto& [part, result] : parts) {
					answers.push_back(result);
				}
				files.WriteAnswers(year, day, answers);
			}
		}
	}

	void CompareResults(const IFiles& files) {
		for (const auto& [year, days] : Results) {
			for (const auto& [day, parts] : days) {
				auto expectedAnswers = files.ReadAnswers(year, day);
				if(!expectedAnswers.has_value()) continue;

				std::vector<std::string> actualAnswers{};
				for (const auto& [part, result] : parts) {
					actualAnswers.push_back(result);
				}
				for(size_t i = 0; i < actualAnswers.size(); i++) {
					if(expectedAnswers->at(i) != actualAnswers.at(i)) {
						Log::Warn(std::format("{}-{}-{}: Expected '{}', got '{}'", year, day, i + 1, expectedAnswers->at(i), actualAnswers.at(i)));
					}
				}
			}
		}
	}
}

bool SolutionRunner::CheckTestsPass(size_t year, size_t day) {
    if (!GetTests().contains(year) || !GetTests()[year].contains(day)) {
        return true;
    }
	for (const auto& [testNum, testFunc] : GetTests()[year][day]) {
		auto testTime = ScopedTimer(MakeKey(year, day, testNum, true), GatherTiming(m_TimingData));
		if (!testFunc()) [[unlikely]] {
			Log::Info(std::format("{}_{} Test {} Fail", year, day, testNum));
			return false;
		}
	}
    return true;
}

// TODO: Consider splitting each part into it's own task
// Also consider allowing a solution to split part 2 into multiple tasks
// running them in parallel, and summing them together
void SolutionRunner::AddSolution(size_t year, size_t day, Tests tests) {
 //   Results[year][day][1] = "";
	//Results[year][day][2] = "";
	Results[year][day] = {};
    auto func = [this, year, day, tests]() {
		if (tests == Tests::Include && !CheckTestsPass(year, day)) [[unlikely]] return;

        for (const auto& [part, func] : GetSolutions()[year][day]) {
            auto input = m_Files->ReadInput(year, day);
            {
                auto partTime = ScopedTimer(MakeKey(year, day, part, false), GatherTiming(m_TimingData));
                auto result = func(input);
                //Results.at(year).at(day).at(part) = result;
				Results.at(year).at(day)[part] = result;
            }
        }
    };

	m_ToRun.emplace_back(func);
}

SolutionRunner::SolutionRunner(std::unique_ptr<IFiles>&& files, Tests tests) 
    : m_Files(std::move(files))
{
	m_ToRun.reserve(GetSolutions().size() * 50); // number of years * number of days * number of parts
	for (const auto& [year, days] : GetSolutions()) {
		for (const auto& [day, parts] : days) {
            AddSolution(year, day, tests);
		}
	}
}

SolutionRunner::SolutionRunner(size_t year, std::unique_ptr<IFiles>&& files) 
    : m_Files(std::move(files))
{
	m_ToRun.reserve(50);
	for (const auto& [day, parts] : GetSolutions()[year]) {
		AddSolution(year, day, Tests::Include);
	}
}

SolutionRunner::SolutionRunner(size_t year, size_t day, std::unique_ptr<IFiles>&& files) 
    : m_Files(std::move(files))
{
    AddSolution(year, day, Tests::Include);
}

void SolutionRunner::Run(const SolutionRunner::Settings& settings) {
	{
		ScopedTimer timer("Wall Clock Time", [](std::string_view label, std::chrono::microseconds elapsed) {
			Log::Info(std::format("\r{}: {}", label, TimeUtils::DurationToString(elapsed)));
			});

		if(settings.Sync) {
			for (const auto& run : m_ToRun) {
				run();
			}
		}
		else {
			auto progressBar = [](size_t, size_t, double percentage) {
				std::cout << "\r" << std::format("{:.2f}%", percentage * 100);
			};
			WhenAll(m_ToRun, progressBar).wait();
		}
	}
	if(settings.Sync) {
		Log::Info("");
	}
	if((settings.OnResult & OnResult::Print) == OnResult::Print) {
		LogResults();
		Log::Info("");
	}
	if ((settings.OnResult & OnResult::Write) == OnResult::Write) {
		WriteResults(*m_Files);
	}
	if ((settings.OnResult & OnResult::Compare) == OnResult::Compare) {
		CompareResults(*m_Files);
	}

	if (settings.PrintTiming) {
		LogTimingData(m_TimingData, settings.TimingSort, settings.TimingFilter);
	}
}

namespace TimingFilters {
	bool SlowProblems(std::string_view, std::chrono::microseconds elapsed) {
		return elapsed > std::chrono::milliseconds(500);
	}

	bool NoTests(std::string_view label, std::chrono::microseconds) {
		return !label.starts_with("Test_");
	}
	bool TestsOnly(std::string_view label, std::chrono::microseconds) {
		return label.starts_with("Test_");
	}

	bool All(std::string_view, std::chrono::microseconds) {
		return true;
	}
}

namespace RunSettings {
	SolutionRunner::Settings FindSlow{
		.Sync = false,
		.PrintTiming = true,
		.OnResult = SolutionRunner::OnResult::Hide,
		.TimingSort = SolutionRunner::SortBy::RunTime,
		.TimingFilter = TimingFilters::SlowProblems
	};

	SolutionRunner::Settings RunAll{
		.Sync = false,
		.PrintTiming = true,
		.OnResult = SolutionRunner::OnResult::Hide,
		.TimingSort = SolutionRunner::SortBy::Problem,
		.TimingFilter = TimingFilters::NoTests
	};

	SolutionRunner::Settings RunOne{
		.Sync = true,
		.PrintTiming = true,
		.OnResult = SolutionRunner::OnResult::Print,
		.TimingSort = SolutionRunner::SortBy::Problem,
		.TimingFilter = TimingFilters::All
	};

	SolutionRunner::Settings ShowAnswers{
		.Sync = true,
		.PrintTiming = false,
		.OnResult = SolutionRunner::OnResult::Print,
		.TimingSort = SolutionRunner::SortBy::Problem,
		.TimingFilter = TimingFilters::All
	};

	SolutionRunner::Settings WriteAnswers {
		.Sync = false,
		.PrintTiming = false,
		.OnResult = SolutionRunner::OnResult::Write,
		.TimingSort = SolutionRunner::SortBy::Problem,
		.TimingFilter = TimingFilters::All
	};

	SolutionRunner::Settings VerifyAnswers {
		.Sync = false,
		.PrintTiming = false,
		.OnResult = SolutionRunner::OnResult::Compare,
		.TimingSort = SolutionRunner::SortBy::Problem,
		.TimingFilter = TimingFilters::All
	};
}