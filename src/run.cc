#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <print>
#include <string>
#include <aux.hpp>
#include <tuple>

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
std::string runcommand(std::string str) {
    FILE* p = popen(str.c_str(), "r");

    char* buffer = new char[PATH_MAX];
	std::string buf;
    while (std::fgets(buffer, sizeof buffer, p) != nullptr) {buf += (std::string){buffer};}

    delete [] buffer;
    return buf;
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

void Run(std::tuple<ActualData, std::string*> data) {
    const ActualData actualdata = std::get<0>(data); std::string* passedfunction = std::get<1>(data);
    if (passedfunction) {
        for (const auto func : actualdata.functions) {
            if (*passedfunction == func->name) {
                for (const auto d : func->functionsdependencies)
                    for (const auto givenfunc : actualdata.functions) if (d == givenfunc->name) runfunction(*givenfunc);
                runfunction(*func);
            }
        } return;
    }
    if (actualdata.defaultgoal) {
        for (const auto d : actualdata.defaultgoal->functionsdependencies)
            for (const auto givenfunc : actualdata.functions) if (d == givenfunc->name) runfunction(*givenfunc);
        runfunction(*actualdata.defaultgoal);
    } else {
        std::cerr << "Seems that there is nothing to be done";
        exit(1);
    }
}