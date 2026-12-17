#include "Runner/IFiles.h"

#include "Utils/InputUtils.h"
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <libloaderapi.h>
#include <filesystem>
#include <memory>
#include <fstream>


namespace {
	std::filesystem::path GetExePath() {
		auto buffer = std::make_unique<char*>(new char[1024]);
		GetModuleFileNameA(nullptr, *buffer, MAX_PATH);
		auto exePath = std::string(*buffer);
		exePath = exePath.substr(0, exePath.find_last_of("/\\"));
		return exePath;
	}

	std::filesystem::path FindDataRoot(std::filesystem::path dir) {
		while(true) {
			auto project = dir / "AdventOfCode";
			if(std::filesystem::is_regular_file(dir / "CMakePresets.json") &&
				std::filesystem::is_regular_file(project / "CMakeLists.txt")) {
				return project;
			}

			auto parent = dir.parent_path();
			if(parent == dir || parent.empty()) throw "Failed to find project root";
			dir = parent;
		}
	}
}

std::vector<std::string> ExeFiles::ReadInput(size_t year, size_t day) const {
    std::vector<std::string> result{};
	auto dataPath = FindDataRoot(GetExePath());
    auto targetFile = dataPath / "Inputs" / std::to_string(year) / ("d" + std::to_string(day) + ".txt");
    auto stream = std::ifstream(targetFile.c_str());
    if (!stream.is_open()) {
        return {};
    }

    std::string line;
    while (std::getline(stream, line)) {
        result.push_back(line);
    }

    return result;
}

std::optional<std::vector<std::string>> ExeFiles::ReadAnswers(size_t year, size_t day) const {
	auto dataPath = FindDataRoot(GetExePath());
	auto targetFile = dataPath / "answers" / std::to_string(year) / ("d" + std::to_string(day) + ".txt");
	auto stream = std::ifstream(targetFile.c_str());
	if(!stream.is_open()) {
		return {};
	}

	std::vector<std::string> lines{};
	std::string line;
	while (std::getline(stream, line)) {
		lines.push_back(line);
	}

	auto groups = SplitNonEmptyGroups(lines);
	std::vector<std::string> result{};
	for(const auto& group : groups) {
		result.push_back(Constexpr::JoinVec('\n', group));
	}

	return result;
}

void ExeFiles::WriteAnswers(size_t year, size_t day, const std::vector<std::string>& answers) const {
	auto dataPath = FindDataRoot(GetExePath());
	auto targetFile = dataPath / "Answers" / std::to_string(year) / ("d" + std::to_string(day) + ".txt");
	std::filesystem::create_directories(targetFile.parent_path());
	auto stream = std::ofstream(targetFile.c_str());
	if (!stream.is_open()) {
		throw std::runtime_error("Failed to open file for writing: " + targetFile.string());
	}

	// answers may contain newlines, expecting 1 or 2 answers to come in
	bool first = true;
	for(const auto& line : answers) {
		if(!first) stream << "\n\n";
		first = false;
		
		stream << line;
	}
}
