#include <aux.hpp>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <iostream>
#include <print>
#include <string>
#include <tuple>

// "notgnu-make" Project...

extern void Parsefl(std::tuple<std::string, std::string *> data,
                    bool debug = false);

std::string programname;

int main(int argc, char **argv) {
    programname = split(argv[0], '/').back();

    std::string filenm = "makefile.nmk";

    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    if (!std::filesystem::exists(filenm)) {
        // Look around for a file to take
        for (const auto fl :
            std::filesystem::directory_iterator(std::filesystem::current_path()))
        if (!std::filesystem::is_directory(fl))
            if (fl.path().string().ends_with(".nmk"))
                filenm = fl.path().string();
    }

    bool debugmode = false;
    std::string *pass = NULL;
    for (int index = 1; index < argc; index++) {
        const std::string Argument = argv[index];

        switch (s2i(Argument)) { // ADD ARGUMENTS
            case s2i("debug"):
            case s2i("-d"):
                debugmode = true;
                break;
            default:
                pass = new std::string;
                pass->append(Argument);
        break;
        }
    }
    if (debugmode)
        std::println("USING FILE: {}", filenm);
    Parsefl(std::make_tuple(filenm, pass), debugmode);

    if (pass)
        delete pass;
    return 0;
}
