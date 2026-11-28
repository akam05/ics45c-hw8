#include <cctype>

std::string to_lowercase(const std::string& str) {
    std::string res = str;
    for (std::size_t i = 0; i < res.length(); i++) {
        res[i] = std::tolower(static_cast<unsigned char>(str[i]));
    }
    return res;
}