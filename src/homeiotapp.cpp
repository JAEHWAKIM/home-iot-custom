#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    if (argc > 1) {
        if (argc == 2 && std::string(argv[1]) == "--help") {
            std::cout << "Usage: homeiotapp\n"
                      << "Home IoT controller scaffold; hardware control is not configured.\n";
            return 0;
        }
        std::cerr << "Usage: homeiotapp\n";
        return 2;
    }

    std::cout << "Home IoT controller scaffold: no device protocol or control commands are configured.\n";
    return 0;
}
