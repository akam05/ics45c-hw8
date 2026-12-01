#include <cctype>

std::string to_lowercase(const std::string& str) {
    std::string res = str;

    std::transform(res.begin(), res.end(), res.begin(), [](unsigned char c) { return std::tolower(c); });

    return result;
}