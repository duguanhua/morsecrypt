#include "morse_encryptor.hpp"

#include <iostream>
#include <string>

int main(int argc, char** argv) {
    std::string input;
    if (argc >= 2) {
        input = argv[1];
        for (int i = 2; i < argc; ++i) {
            input += ' ';
            input += argv[i];
        }
    } else {
        std::getline(std::cin, input);
    }

    try {
        std::string morse = morsecrypt::to_morse(input);
        std::string cipher = morsecrypt::prime_shuffle(morse);

        std::cout << "Plaintext: " << input << "\n";
        std::cout << "Morse:     " << morse << "\n";
        std::cout << "Cipher:    " << cipher << "\n";

        std::string recovered_morse = morsecrypt::prime_unshuffle(cipher);
        std::string recovered_text  = morsecrypt::from_morse(recovered_morse);

        std::cout << "Unshuffle: " << recovered_morse << "\n";
        std::cout << "Decoded:   " << recovered_text << "\n";
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}