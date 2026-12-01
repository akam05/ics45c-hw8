#include <string>
#include <algorithm>
#include <cctype>

std::string to_lowercase(const std::string& str) {
    std::string res = str;

    std::transform(res.begin(), res.end(), res.begin(), [](unsigned char c) { return std::tolower(c); });

    return result;
}

std::set<std::string> load_stopwords(std::istream& stopwords) {
    std::set<std::string> res;

    std::transform(
        std::istream_iterator<std::string>{stopwords},
        std::istream_iterator<std::string>{}, std::inserter(result, result.end()), to_lowercase
    );

    return result; 
}