#include <aux.hpp>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <format>
#include <fstream>
#include <iostream>
#include <print>
#include <sstream>
#include <string>
#include <tuple>
#include <vector>

std::vector<std::tuple<std::string, int>> FileToVector(std::string filenm) {
    std::ifstream f (filenm); std::string l; int al = 1; std::vector<std::tuple<std::string, int>> b;
    while (std::getline(f, l)) {
        b.push_back(std::make_tuple(l, al)); al++;
    }
    f.close();
    return b;
}

bool ischarin(std::string b, char c) {for (char l : b) if (l == c) return true; return false;}
bool tabdetect(std::string line) {for (char c : line)if (c == '\t') return true; return false;}
bool isempty(std::string str) {for (char c : str) if ((c >= 0x21) && (c <= 0x7E) || c == '\t') return false; return true;}
int tabsize(std::string line) {int startingChar = 0; for (char c : line) { if ((c >= 0x21) && (c <= 0x7E)) break; startingChar++; } return startingChar;}
bool isintuple(std::vector<std::tuple<std::string, std::string>> vec, std::string name) {for (const auto tuple : vec) if (name == std::get<0>(tuple)) return true; return false;}
std::vector<std::string> split(std::string str, char delimeter) {
    std::vector<std::string> tokens; std::stringstream ss(str); std::string token;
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

extern void Run(std::tuple<ActualData, std::string*> data);
void Parsefl(std::tuple<std::string, std::string*> data, bool debug) {
    const std::string filenm = std::get<0>(data); std::string* passedfunction = std::get<1>(data);
    const std::vector<std::tuple<std::string, int>> Lines = FileToVector(filenm);
    ActualData Data;

    if (debug) std::println("HERE: parse.cc, {}", get_linux_executable_directory().string());

    // Pre-defined vars
    Data.vars.push_back(std::make_tuple("MAKE", get_linux_executable_directory().string()));
    Data.vars.push_back(std::make_tuple("DIR", std::filesystem::current_path()));

    Function* ActualFunc = NULL;
    std::tuple<bool, int, void*> nextline_is_component;
    for (const auto tuple : Lines) {
        std::string Line = std::get<0>(tuple);
        const int LineNum = std::get<1>(tuple);
        const bool TAB = tabdetect(Line);
        const auto partsbwspaces = split(Line);

        // Vars
        std::string replace;
        for (std::string partw : partsbwspaces) {
            if (debug) std::println("TESTING IF ITS VAR: {}", partw);
            if (partw.starts_with('%') && ischarin(partw, '#')) {
                const std::vector<std::string> partsdivided = split(partw, '#');
                std::string part = partsdivided.front();
                if (debug) std::println("VAR WANTED: {}", partw);
                part.erase(0, 1);

                if (isintuple(Data.vars, part)) { if (debug) std::println("IT IS");
                    for (const auto vardata : Data.vars) {
                        if (debug) std::println("VAR: {}", std::get<1>(vardata));
                        if (std::get<0>(vardata) == part) {
                            replace += ' ' + std::get<1>(vardata);
                            if (partsdivided.size() > 1) replace += partsdivided.back();
                        }
                    }
                    if (replace.at(0)==' ') replace.erase(0, 1);
                }
                else {
                    if (debug) std::println("IT ISNT, USING THE ORIGINAL STRING");
                    replace += ' ' + partw; if (replace.at(0)==' ') replace.erase(0, 1);
                    continue;
                }
            } else if (!partw.starts_with('%')) {
                replace += ' ' + partw; if (replace.at(0)==' ') replace.erase(0, 1);
            }
            if (debug) std::println("FINAL REMPLACE: {}", replace); Line = replace;
        }

        if (std::get<0>(nextline_is_component)) {
            const int index = std::get<1>(nextline_is_component);
            Function* Func = (Function*)std::get<2>(nextline_is_component);
            std::string remplace = Line; remplace.erase(0, tabsize(Line));

            if (debug) std::println("{} = SIZE: {}", (void*) Func, Func->subfunctions.size());

            std::get<0>(Func->subfunctions.at(index)) += std::format("\n\t{}", remplace);
            if (debug) std::println("INDEX COMPLEMENT: {}", nextline_is_component);
            Line.clear();
        }
        std::get<0>(nextline_is_component) = false;

        if (isempty(Line)) continue;

        // Comments
        if (Line.starts_with('#')) continue;

        // Functions
        if (debug) std::println("LINE: {}", Line);
        if (ischarin(Line, ':') && !TAB && !std::get<0>(nextline_is_component)) {
            if (debug) std::println("FUNCTION: {}", Line);
            std::vector<std::string> parts = split(Line, ':');

            Function* func = new Function;
            func->name = parts.at(0);
            ActualFunc = func;

            if (debug) std::println("DIVIDED PARTS SIZE: {}", parts.size());

            if (parts.size() > 1) {
                for (const std::string &dependency : split(parts.at(1))) func->functionsdependencies.push_back(dependency);
                for (int i = 0; i < func->functionsdependencies.size(); i++) if (func->functionsdependencies.at(i).empty()) func->functionsdependencies.erase(func->functionsdependencies.begin() + i);
            }

            Data.functions.push_back(func);
            if (debug) std::println("NEW FUNCTION: {}", ActualFunc->name);
        }
        if (TAB && !std::get<0>(nextline_is_component)) {
            if ( !ActualFunc ) {
                std::cerr << "Keyword invalid! At line: " << LineNum;
                exit(1);
            }
            if (debug) std::println("PUTTING SUB-FUNCTION ({}, Type {}) INTO {}", Line, (int)returnmode(Line.c_str()), ActualFunc->name);

            ActualFunc->subfunctions.push_back(std::make_tuple(Line, returnmode(Line.c_str())));
            if (Line.ends_with('\\')) nextline_is_component = std::make_tuple(true, ActualFunc->subfunctions.size() - 1, ActualFunc);

            if (debug) for (const auto as : ActualFunc->subfunctions) std::println("SUB-FUNCTION: {}, FUNCTION FATHER: {}", std::get<0>(as), ActualFunc->name);
        }

        // Vars
        if (!TAB && ischarin(Line, ';')) {
            if (debug) std::println("VAR DETECTED: {}", LineNum);
            auto parts = split(Line, ';');
            const std::string varname = parts.at(0);

            for (int i = 0; i < parts.size(); i++) if (isempty(parts[i])) parts.erase(parts.begin() + i);
            if (parts.size() <= 1) {
                std::cerr << "Define the fucking variable! At line: " << LineNum;
                exit(1);
            }
            std::string varvalue = parts.at(1);

            // Parse functions
            const std::vector<std::string> varparts = split(varvalue);
            bool shellcommand = false; std::string commandshell;
            for (int index = 0; index < varparts.size(); index++) {
                const std::string part = varparts.at(index);
                if (part == "~shell") {shellcommand = !shellcommand; continue;}
				if (part.empty()) continue;
                if (shellcommand) {
                    commandshell += ' ' + part;
                    if (debug) std::println("FORMING COMMANDSHELL: {}", part);
                }
            }
            if (debug) std::println("USING SHELL COMMAND: {}", commandshell);
			if (commandshell.size()) if (commandshell.at(0)==' ') commandshell.erase(0, 1);
            if (!commandshell.empty()) {varvalue = runcommand(commandshell); if (varvalue.back() == '\n') varvalue.erase(varvalue.end() - 1);}

            Data.vars.push_back(std::make_tuple(varname, varvalue));
        }

        if (debug) std::println("VALID TAB: {}, SIZE: {}", TAB, tabsize(Line));
        Data.defaultgoal = ActualFunc;

        if (debug) for (const auto i : Data.functions) std::println("FUNCTION AVAIBLE: {}", i->name);
    }
    Run(std::make_tuple(Data, passedfunction));
}
