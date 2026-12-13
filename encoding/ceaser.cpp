// g++ -std=c++17 -Wall -Wextra -O2 caesar.cpp -o caesar
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cstdlib>

char caesar(char c, int shift) {
    shift = ((shift % 26) + 26) % 26;

    if (c >= 'a' && c <= 'z') {
        return (c - 'a' + shift) % 26 + 'a';
    }

    if (c >= 'A' && c <= 'Z') {
        return (c - 'A' + shift) % 26 + 'A';
    }

    return c;
}

std::string transform(const std::string& text, int shift) {
    std::string result;
    result.reserve(text.size());

    for (char c : text) {
        result += caesar(c, shift);
    }

    return result;
}

void usage(const char* program) {
    std::cerr
        << "Usage: " << program << " [OPTIONS] [FILE]\n\n"
        << "Options:\n"
        << "  -e          Encode\n"
        << "  -d          Decode\n"
        << "  -s NUM      Shift amount\n"
        << "  -a          Try all shifts\n"
        << "  -h          Show help\n\n"
        << "Input defaults to stdin.\n";
}

int main(int argc, char* argv[]) {
    bool encode = false;
    bool decode = false;
    bool all = false;

    int shift = 0;
    std::string filename;

    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];

        if (arg == "-e") {
            encode = true;
        }
        else if (arg == "-d") {
            decode = true;
        }
        else if (arg == "-a") {
            all = true;
        }
        else if (arg == "-s") {
            if (++i >= argc) {
                std::cerr << "Missing shift value\n";
                return 1;
            }

            try {
                shift = std::stoi(argv[i]);
            }
            catch (...) {
                std::cerr << "Invalid shift value\n";
                return 1;
            }
        }
        else if (arg == "-h" || arg == "--help") {
            usage(argv[0]);
            return 0;
        }
        else if (!arg.empty() && arg[0] == '-') {
            std::cerr << "Unknown option: " << arg << '\n';
            return 1;
        }
        else if (filename.empty()) {
            filename = arg;
        }
        else {
            std::cerr << "Too many input files\n";
            return 1;
        }
    }

    if (encode && decode) {
        std::cerr << "Choose either -e or -d\n";
        return 1;
    }

    if (all && (encode || decode)) {
        std::cerr << "Cannot combine -a with -e or -d\n";
        return 1;
    }

    if (!all && !encode && !decode) {
        std::cerr << "Specify -e, -d, or -a\n";
        usage(argv[0]);
        return 1;
    }

    std::ifstream file;

    std::istream* input = &std::cin;

    if (!filename.empty()) {
        file.open(filename, std::ios::binary);

        if (!file) {
            std::cerr << "Cannot open file: " << filename << '\n';
            return 1;
        }

        input = &file;
    }

std::string text{
    std::istreambuf_iterator<char>(*input),
    std::istreambuf_iterator<char>()
};

    if (all) {
        for (int i = 1; i < 26; i++) {
            std::cout << "Shift " << i << ": "
                      << transform(text, i) << '\n';
        }
    }
    else {
        if (decode) {
            shift = -shift;
        }

        std::cout << transform(text, shift);
    }

    return 0;
}
