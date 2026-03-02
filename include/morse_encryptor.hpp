#pragma once

#include <string>

namespace morsecrypt {

std::string to_morse(const std::string& text);
std::string from_morse(const std::string& morse);

std::string prime_shuffle(const std::string& s);
std::string prime_unshuffle(const std::string& s);

std::string encrypt(const std::string& text);
std::string decrypt_to_morse(const std::string& cipher);
std::string decrypt_to_text(const std::string& cipher);

} // namespace morsecrypt