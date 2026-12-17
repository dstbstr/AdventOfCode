#include "Runner/IFiles.h"
#include "Runner/SolutionRunner.h"
#include "Runner/BenchmarkRunner.h"
#include "Logging/AocLogs.h"
#include "Logging/LogStream.h"

#include <CliParser/CliParser.h>

StdLogWriter stdLogWriter{};

using namespace std::chrono_literals;

int main(int argc, char** argv) {
    if(argc > 1) {
        auto outErrors = LogStream(Log::Error);
		return CliParser::Run(argc, argv, outErrors);
    } else {
        //auto runner = SolutionRunner(2027, std::make_unique<ExeFiles>());
        //runner.Run(RunSettings::RunAll);
        //runner.Run(RunSettings::WriteAnswers);
		//runner.Run(RunSettings::VerifyAnswers);

        auto runner = SolutionRunner(2027, 1, std::make_unique<ExeInputReader>());
        runner.Run(RunSettings::RunOne);
        
		//auto runner = BenchmarkRunner(std::make_unique<ExeInputReader>(), 2026, 9, 3s);
        //runner.Compare(2, 3);
        //runner.Compare(2, 4);
    }
}

