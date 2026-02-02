#include <aux.hpp>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <tuple>
#include <vector>

std::vector<std::tuple<std::string, int>> FileToVector(std::string filenm) {
    std::ifstream f (filenm);
    
    std::string l;
    int al = 1;
    std::vector<std::tuple<std::string, int>> b;
    while (std::getline(f, l)) {
        b.push_back(std::make_tuple(l, al));
        al++;
    }

    f.close();

    return b;
}

bool ischarin(std::string b, char c) {for (char l : b) if (l == c) return true; return false;}
bool tabdetect(std::string line) {
    int startingChar = 0;
    for (char c : line) {
        if ((c >= 0x21) && (c <= 0x7E)) break;
        startingChar++;
    }
    if (startingChar >= 4) return true;
    return false;
}
int tabsize(std::string line) {
    int startingChar = 0;
    for (char c : line) {
        if ((c >= 0x21) && (c <= 0x7E)) break;
        startingChar++;
    }
    return startingChar;
}
std::vector<std::string> split(std::string str, char delimeter = ' ') {
    std::vector<std::string> tokens;
    std::stringstream ss(str);
    std::string token;

    while (std::getline(ss, token, delimeter)) tokens.push_back(token);

    return tokens;
}
enum SemiFunctionModes returnmode(const char* str) {
    char twobytes[3];

    for (int i = 0; i < 2; i++) twobytes[i] = str[tabsize(str) + i]; twobytes[2] = 0;

    bool dontshow = false, ignoreiferr = false;

    if (ischarin(twobytes, '@')) dontshow = true;
    if (ischarin(twobytes, '-')) ignoreiferr = true;

    if (dontshow && ignoreiferr) return BOTH; if (dontshow) return DONTSHOW; if (ignoreiferr) return IGNOREIFERR;
    return PLAINTEXT;
}

extern void Run(ActualData data);
void Parsefl(std::string filenm) {
    const std::vector<std::tuple<std::string, int>> Lines = FileToVector(filenm);
    ActualData Data;

    Function* ActualFunc = NULL;
    for (const auto tuple : Lines) {
        std::string Line = std::get<0>(tuple);
        const int LineNum = std::get<1>(tuple);

        // Functions
        if (ischarin(Line, ':') && !tabdetect(Line)) {
            std::vector<std::string> parts = split(Line, ':');

            Function func;
            func.name = parts.at(0);

            if (!func.name.size()+1 == Line.size()) {
                for (const std::string dependency : split(parts.at(1))) func.functionsdependencies.push_back(dependency);
                for (int i = 0; i < func.functionsdependencies.size(); i++) if (func.functionsdependencies.at(i).empty()) func.functionsdependencies.erase(func.functionsdependencies.begin() + i);
            }

            Data.functions.push_back(func);
            ActualFunc = &Data.functions.at(Data.functions.size() - 1);
        }
        if (tabdetect(Line)) {
            if ( !ActualFunc ) {
                std::cerr << "Keyword invalid! At line: " << LineNum;
                exit(1);
            }
            ActualFunc->subfunctions.push_back(std::make_tuple(Line, returnmode(Line.c_str())));
        }
        Data.defaultgoal = ActualFunc;
    }
    Run(Data);
}