#include <cstdio>
#include <cstdlib>
#include <print>
#include <string>
#include <aux.hpp>

int runcommand(std::string str, enum SemiFunctionModes mod) {
    FILE* p = popen(str.c_str(), "r");

    if (mod != DONTSHOW && mod != BOTH) {
        str.erase(0, tabsize(str));
        std::println("{}", str);
    }
    char* buffer = new char[512];
    while (std::fgets(buffer, sizeof buffer, p) != nullptr) std::print("{}", buffer);

    delete [] buffer;
    return pclose(p) / 256;
}
void runfunction(Function func) {
    for (const auto sub : func.subfunctions) {
        std::string str = std::get<0>(sub);
        if (std::get<1>(sub) == IGNOREIFERR || std::get<1>(sub) == DONTSHOW) str.erase(0, tabsize(str) + 1);
        else if (std::get<1>(sub) == BOTH) str.erase(0, tabsize(str) + 2);

        const int status = runcommand(str, std::get<1>(sub));
        if (status != 0 && \
            (std::get<1>(sub) != IGNOREIFERR && std::get<1>(sub) != BOTH)) {
                std::println("[Notgnu-makefile exited with code error: {}]", status);
                exit(status);
            }
    }
}

void Run(ActualData data) {
    if (data.defaultgoal) {       
        for (const auto d : data.defaultgoal->functionsdependencies)
            for (const auto givenfunc : data.functions) if (d == givenfunc.name) runfunction(givenfunc);
        runfunction(*data.defaultgoal);
    }
}