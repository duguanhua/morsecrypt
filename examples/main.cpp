#include "morse_encryptor.hpp"

#include <iostream>
#include <string>

static std::string join_args(int argc, char** argv, int start_idx) {
    std::string s;
    for (int i = start_idx; i < argc; ++i) {
        if (i > start_idx) s += ' ';
        s += argv[i];
    }
    return s;
}

int main(int argc, char** argv) {
    try {
        // Usage:
        //   morsecrypt_demo.exe encrypt "<mesage to encrypt>"
        //   morsecrypt_demo.exe decrypt "<ciphertext>"
        //   morsecrypt_demo.exe morse "<morse tokens with / for spaces>"
        //
        // If no mode is given, defaults to encrypting the whole input line.

        if (argc >= 2) {
            std::string mode = argv[1];

            if (mode == "morse") {
                if (argc < 3) {
                    std::cerr << "Usage: morsecrypt_demo.exe morse \"<morse>\"\n";
                    return 1;
                }
                std::string morse = join_args(argc, argv, 2);
                std::cout << morsecrypt::from_morse(morse) << "\n";
                return 0;
            }

            if (mode == "decrypt") {
                if (argc < 3) {
                    std::cerr << "Usage: morsecrypt_demo.exe decrypt \"<ciphertext>\"\n";
                    return 1;
                }
                std::string cipher = join_args(argc, argv, 2);
                std::cout << morsecrypt::decrypt_to_text(cipher) << "\n";
                return 0;
            }

            if (mode == "encrypt") {
                if (argc < 3) {
                    std::cerr << "Usage: morsecrypt_demo.exe encrypt \"<plaintext>\"\n";
                    return 1;
                }
                std::string text = join_args(argc, argv, 2);
                std::cout << morsecrypt::encrypt(text) << "\n";
                return 0;
            }
        }

        // Default: read a line and encrypt
        std::string input;
        std::getline(std::cin, input);
        std::cout << morsecrypt::encrypt(input) << "\n";
        return 0;

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
}