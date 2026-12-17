#include "Runner/IFiles.h"
#include "Runner/SolutionRunner.h"
#include "Runner/BenchmarkRunner.h"
#include "Logging/AocLogs.h"
#include "Logging/LogStream.h"

#include <CliParser/CliParser.h>

StdLogWriter stdLogWriter{};

using namespace std::chrono_literals;
void FindBestTimes(size_t year) {

    std::chrono::microseconds totalTime{};
    for (size_t day = 1; day <= 25; day++) {
        BenchmarkRunner runner{ std::make_unique<ExeFiles>(), year, day, 5s };
        auto bestTime = runner.FindBest(1);
        totalTime += bestTime;
        Log::Info(std::format("{}-{}-1: {}", year, day, bestTime));
        if (day < 25) {
            bestTime = runner.FindBest(2);
            totalTime += bestTime;
            Log::Info(std::format("{}-{}-2: {}", year, day, bestTime));
        }
    }

    Log::Info(std::format("Best possible time: {}ms", std::chrono::duration_cast<std::chrono::milliseconds>(totalTime).count()));
}

int main(int argc, char** argv) {
    if(argc > 1) {
        auto outErrors = LogStream(Log::Error);
		return CliParser::Run(argc, argv, outErrors);
    } else {
        auto runner = SolutionRunner(2019, std::make_unique<ExeFiles>());
        //runner.Run(RunSettings::ShowAnswers);
        //runner.Run(RunSettings::WriteAnswers);
		runner.Run(RunSettings::VerifyAnswers);

        //auto runner = SolutionRunner(2015, 20, std::make_unique<ExeInputReader>());
        //runner.Run(RunSettings::RunOne);
        
		//auto runner = BenchmarkRunner(std::make_unique<ExeInputReader>(), 2026, 9, 3s);
        //runner.Compare(2, 3);
        //runner.Compare(2, 4);
    }
}

