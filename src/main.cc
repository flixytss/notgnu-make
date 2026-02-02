#include <filesystem>
#include <string>

// "notgnu-make" Project...

extern void Parsefl(std::string filenm);

int main(int argc, char** argv) {
    if ( argc <= 1 ) {
        std::string filenm = "makefile.nmk";

        if ( !std::filesystem::exists(filenm) ) {
            // Look around for a file to take
            for (const auto fl : std::filesystem::directory_iterator(std::filesystem::current_path()))
                if ( !std::filesystem::is_directory(fl) ) if ( fl.path().string().ends_with(".nmk") )
                    filenm = fl.path().string();
        }
        Parsefl(filenm);

        return 0;
    }

    for (int index = 0; index < argc ; index++) {
        // TODO
    }

    return 0;
}