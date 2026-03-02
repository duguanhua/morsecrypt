#include "morse_encryptor.hpp"

#include <algorithm>
#include <cctype>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace morsecrypt {
namespace {

std::unordered_map<char, std::string> build_char_to_morse() {
    return {
        {'A', ".-"},    {'B', "-..."},  {'C', "-.-."},  {'D', "-.."},   {'E', "."},
        {'F', "..-."},  {'G', "--."},   {'H', "...."},  {'I', ".."},    {'J', ".---"},
        {'K', "-.-"},   {'L', ".-.."},  {'M', "--"},    {'N', "-."},    {'O', "---"},
        {'P', ".--."},  {'Q', "--.-"},  {'R', ".-."},   {'S', "..."},   {'T', "-"},
        {'U', "..-"},   {'V', "...-"},  {'W', ".--"},   {'X', "-..-"},  {'Y', "-.--"},
        {'Z', "--.."},

        {'0', "-----"}, {'1', ".----"}, {'2', "..---"}, {'3', "...--"}, {'4', "....-"},
        {'5', "....."}, {'6', "-...."}, {'7', "--..."}, {'8', "---.."}, {'9', "----."},

        {'.', ".-.-.-"}, {',', "--..--"}, {'?', "..--.."}, {'\'', ".----."},
        {'!', "-.-.--"}, {'(', "-.--."}, {')', "-.--.-"}, {':', "---..."},
        {';', "-.-.-."}, {'=', "-...-"}, {'+', ".-.-."}, {'-', "-....-"},
        {'_', "..--.-"}, {'\"', ".-..-."}, {'$', "...-..-"}, {'@', ".--.-."}
    };
}

std::unordered_map<std::string, char> build_morse_to_char(
    const std::unordered_map<char, std::string>& c2m
) {
    std::unordered_map<std::string, char> m2c;
    m2c.reserve(c2m.size());
    for (const auto& kv : c2m) {
        m2c.emplace(kv.second, kv.first);
    }
    return m2c;
}

std::vector<size_t> primes_up_to(size_t n) {
    std::vector<size_t> primes;
    if (n < 2) return primes;

    std::vector<char> is_prime(n + 1, true);
    is_prime[0] = false;
    is_prime[1] = false;

    for (size_t p = 2; p * p <= n; ++p) {
        if (!is_prime[p]) continue;
        for (size_t k = p * p; k <= n; k += p) is_prime[k] = false;
    }
    for (size_t i = 2; i <= n; ++i) {
        if (is_prime[i]) primes.push_back(i);
    }
    return primes;
}

std::vector<size_t> prime_permutation(size_t n) {
    std::vector<size_t> indices;
    indices.reserve(n);
    for (size_t i = 1; i <= n; ++i) indices.push_back(i);

    std::vector<size_t> perm;
    perm.reserve(n);

    while (true) {
        const size_t m = indices.size();
        const auto primes = primes_up_to(m);
        if (primes.empty()) {
            perm.insert(perm.end(), indices.begin(), indices.end());
            break;
        }

        std::vector<char> pick(m + 1, false);
        for (size_t p : primes) pick[p] = true;

        std::vector<size_t> extracted;
        std::vector<size_t> remainder;
        extracted.reserve(primes.size());
        remainder.reserve(m - primes.size());

        for (size_t pos = 1; pos <= m; ++pos) {
            if (pick[pos]) extracted.push_back(indices[pos - 1]);
            else remainder.push_back(indices[pos - 1]);
        }

        perm.insert(perm.end(), extracted.begin(), extracted.end());
        indices.swap(remainder);
    }

    return perm;
}

} // namespace

std::string to_morse(const std::string& text) {
    static const auto c2m = build_char_to_morse();

    std::vector<std::string> tokens;
    tokens.reserve(text.size());

    bool last_was_word_sep = true;
    for (unsigned char uc : text) {
        char ch = static_cast<char>(uc);

        if (std::isspace(static_cast<unsigned char>(ch))) {
            if (!last_was_word_sep && !tokens.empty()) {
                tokens.push_back("/"); // word separator token
                last_was_word_sep = true;
            }
            continue;
        }

        char up = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
        auto it = c2m.find(up);
        if (it == c2m.end()) {
            throw std::invalid_argument(std::string("Unsupported character for Morse: '") + ch + "'");
        }
        tokens.push_back(it->second);
        last_was_word_sep = false;
    }

    while (!tokens.empty() && tokens.back() == "/") tokens.pop_back();

    std::ostringstream oss;
    for (size_t i = 0; i < tokens.size(); ++i) {
        if (i) oss << ' ';
        oss << tokens[i];
    }
    return oss.str();
}

std::string from_morse(const std::string& morse) {
    static const auto c2m = build_char_to_morse();
    static const auto m2c = build_morse_to_char(c2m);

    std::istringstream iss(morse);
    std::ostringstream out;

    std::string tok;
    while (iss >> tok) {
        if (tok == "/") {
            out << ' ';
            continue;
        }

        auto it = m2c.find(tok);
        if (it == m2c.end()) {
            throw std::invalid_argument("Unsupported Morse token: " + tok);
        }
        out << it->second;
    }
    return out.str();
}

std::string prime_shuffle(const std::string& s) {
    std::string result;
    std::string cur = s;
    result.reserve(s.size());

    while (true) {
        const size_t n = cur.size();
        const auto primes = primes_up_to(n);
        if (primes.empty()) {
            result += cur;
            break;
        }

        std::vector<char> pick(n + 1, false);
        for (size_t p : primes) pick[p] = true;

        std::string extracted;
        std::string remainder;
        extracted.reserve(primes.size());
        remainder.reserve(n - primes.size());

        for (size_t pos = 1; pos <= n; ++pos) {
            char ch = cur[pos - 1];
            if (pick[pos]) extracted.push_back(ch);
            else remainder.push_back(ch);
        }

        result += extracted;
        cur.swap(remainder);
    }

    return result;
}

std::string prime_unshuffle(const std::string& s) {
    const size_t n = s.size();
    const auto perm = prime_permutation(n);

    std::string plain(n, '\0');
    for (size_t k = 0; k < n; ++k) {
        const size_t original_pos_1based = perm[k];
        plain[original_pos_1based - 1] = s[k];
    }
    return plain;
}

std::string encrypt(const std::string& text) {
    return prime_shuffle(to_morse(text));
}

std::string decrypt_to_morse(const std::string& cipher) {
    return prime_unshuffle(cipher);
}

std::string decrypt_to_text(const std::string& cipher) {
    return from_morse(prime_unshuffle(cipher));
}

} // namespace morsecrypt