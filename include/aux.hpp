#pragma once

#include <string>
#include <tuple>
#include <vector>

constexpr long s2i(std::string b){ long l = 0; for (char c : b) l += c; return l; }
int tabsize(std::string line);

typedef enum SemiFunctionModes {
    PLAINTEXT = 0,
    IGNOREIFERR = 1,
    DONTSHOW = 2,
    BOTH = IGNOREIFERR | DONTSHOW,
    NONE = -1
} SemiFunctionModes;
struct Function {
    std::string name;
    std::vector<std::string> functionsdependencies;
    std::vector<std::tuple<std::string, SemiFunctionModes>> subfunctions;
};
struct Variable {
    std::string name;
    std::string value;
};

typedef struct ActualData {
    std::vector<struct Function*> functions;
    std::vector<struct Variable> vars;
    struct Function* defaultgoal = NULL;
} ActualData;