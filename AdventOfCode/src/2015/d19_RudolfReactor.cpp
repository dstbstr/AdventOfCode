#include "Common.h"

SOLUTION(2015, 19) {
	using Transforms = Constexpr::Map<std::string, std::vector<std::string>, 100>;
	using RTransforms = Constexpr::Map<std::string, std::string, 100>;
	using MoleculeSet = Constexpr::Set<std::string, 100'000>;

    constexpr void ParseTransform(const std::string & line, Transforms& transforms, RTransforms& reverseTransforms) {
        auto s = Constexpr::Split(line, " => ");
        auto from = std::string(s[0]);
        auto to = std::string(s[1]);
        
        transforms[from].emplace_back(to);
        reverseTransforms[to] = from;
    }

    constexpr void ExtractMolecules(const std::string& initial, u32 strLen, const Transforms& transforms, MoleculeSet& outMolecules) {
        for (size_t i = 0; i < initial.size(); i++) {
            auto candidate = initial.substr(i, strLen);
            if (transforms.contains(candidate)) {
                for (const auto& replacement : transforms.at(candidate)) {
                    auto molecule = initial.substr(0, i) + replacement;
                    if (initial.size() > strLen + i) {
                        molecule += initial.substr(i + strLen);
                    }
                    outMolecules.insert(molecule);
                }
            }
        }
    }

    constexpr bool CollapseMolecule(std::string& molecule, const RTransforms& reverseTransforms) {
        for (const auto& key : reverseTransforms.GetKeys()) {
            if (molecule.find(key) != molecule.npos) {
                molecule = molecule.replace(molecule.find(key), key.size(), reverseTransforms.at(key));
                return true;
            }
        }

        return false;
    }

    PART(1) {
        auto groups = SplitInputIntoGroups(lines);
        Transforms transforms;
        RTransforms reverseTransforms;
        for (const auto& line : groups[0]) {
            ParseTransform(line, transforms, reverseTransforms);
        }

        MoleculeSet molecules;
        ExtractMolecules(groups[1][0], 1, transforms, molecules);
        ExtractMolecules(groups[1][0], 2, transforms, molecules);

        return molecules.size();
    }
    PART(2) {
        auto groups = SplitInputIntoGroups(lines);
        Transforms transforms;
        RTransforms reverseTransforms;
        for (const auto& line : groups[0]) {
            ParseTransform(line, transforms, reverseTransforms);
        }

        size_t steps = 0;
        std::string running = groups[1][0];
        while (true) {
            if (!CollapseMolecule(running, reverseTransforms)) break;
            steps++;
        }
        return steps;
    }

    TEST(1) {
        std::vector<std::string> lines = {
            "H => HO",
            "H => OH",
            "O => HH",
            "",
            "HOH"
        };

        return std::get<size_t>(Part1(lines)) == 4;
    }
}