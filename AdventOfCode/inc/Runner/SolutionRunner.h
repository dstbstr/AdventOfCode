#pragma once

#include "Runner/IFiles.h"
#include <chrono>
#include <functional>
#include <map>
#include <optional>
#include <utility>
#include <vector>

class SolutionRunner {
public:
	enum struct SortBy {
		RunTime,
		Problem
	};

	enum struct Tests {
		Include,
		Exclude
	};

	enum struct OnResult {
		Hide = 0,
		Print = 1 << 0,
		Write = 1 << 1,
		Compare = 1 << 2
	};

	struct Settings {
		bool Sync{ false };
		bool PrintTiming{ false };
		OnResult OnResult{ OnResult::Hide };
		SortBy TimingSort{ SortBy::RunTime };
		std::optional<std::function<bool(std::string_view, std::chrono::microseconds)>> TimingFilter{std::nullopt};
	};

	SolutionRunner(std::unique_ptr<IFiles>&& files, Tests tests = Tests::Include);
	SolutionRunner(size_t year, std::unique_ptr<IFiles>&& files);
	SolutionRunner(size_t year, size_t day, std::unique_ptr<IFiles>&& files);

	void Run(const Settings& settings);

private:
	std::unique_ptr<IFiles> m_Files{nullptr};
	std::map<std::string, std::chrono::microseconds> m_TimingData{};
	std::vector<std::function<void()>> m_ToRun;

	bool CheckTestsPass(size_t year, size_t day);
	void AddSolution(size_t year, size_t day, Tests tests = Tests::Include);
};

constexpr SolutionRunner::OnResult operator|(SolutionRunner::OnResult lhs, SolutionRunner::OnResult rhs) {
	return static_cast<SolutionRunner::OnResult>(std::to_underlying(lhs) | std::to_underlying(rhs));
}
constexpr SolutionRunner::OnResult operator&(SolutionRunner::OnResult lhs, SolutionRunner::OnResult rhs) {
	return static_cast<SolutionRunner::OnResult>(std::to_underlying(lhs) & std::to_underlying(rhs));
}

namespace TimingFilters {
	bool SlowProblems(std::string_view, std::chrono::microseconds elapsed);
	bool NoTests(std::string_view label, std::chrono::microseconds);
	bool TestsOnly(std::string_view label, std::chrono::microseconds);
	bool All(std::string_view, std::chrono::microseconds);
}

namespace RunSettings {
	extern SolutionRunner::Settings FindSlow;
	extern SolutionRunner::Settings RunAll;
	extern SolutionRunner::Settings RunOne;
	extern SolutionRunner::Settings ShowAnswers;
	extern SolutionRunner::Settings WriteAnswers;
	extern SolutionRunner::Settings VerifyAnswers;
}