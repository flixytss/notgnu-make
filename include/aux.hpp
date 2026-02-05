#pragma once

#include <filesystem>
#include <stdexcept>
#include <string>
#include <tuple>
#include <vector>
#include <unistd.h>  
#include <limits.h>

#define PATH_MAX 4096

constexpr long s2i(std::string b){ long l = 0; for (char c : b) l += c; return l; }
int tabsize(std::string line);
std::vector<std::string> split(std::string str, char delimeter = ' ');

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

typedef struct ActualData {
    std::vector<struct Function*> functions;
    std::vector<std::tuple<std::string, std::string>> vars;
    struct Function* defaultgoal = NULL;
} ActualData;

extern std::string programname;
static std::filesystem::path get_linux_executable_directory() {  
    char buffer[PATH_MAX];
    ssize_t length = readlink("/proc/self/exe", buffer, sizeof(buffer) - 1);  
 
    if (length == -1) throw std::runtime_error("readlink failed"); buffer[length] = '\0';
    std::filesystem::path exe_path((std::string){buffer} + '/' + programname);
 
    return exe_path.parent_path();
}
int runcommand(std::string str, enum SemiFunctionModes mod);
std::string runcommand(std::string str);