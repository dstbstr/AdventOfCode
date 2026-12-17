#pragma once

#include <vector>
#include <string>

struct IFiles {
	virtual ~IFiles() = default;
	virtual std::vector<std::string> ReadInput(size_t year, size_t day) const = 0;
	virtual std::optional<std::vector<std::string>> ReadAnswers(size_t year, size_t day) const = 0;
	virtual void WriteAnswers(size_t year, size_t day, const std::vector<std::string>& answers) const = 0;
};

struct ExeFiles : public IFiles{
	std::vector<std::string> ReadInput(size_t year, size_t day) const override;
	std::optional<std::vector<std::string>> ReadAnswers(size_t year, size_t day) const override;
	void WriteAnswers(size_t year, size_t day, const std::vector<std::string>& answers) const override;
};
