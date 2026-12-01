#include "mapset.hpp"
#include <string>
#include <algorithm>
#include <cctype>
#include <iterator>
#include <istream>
#include <ostream>

std::string to_lowercase(const std::string& str) {
    std::string res = str;

    std::transform(res.begin(), res.end(), res.begin(), [](unsigned char c) { return std::tolower(c); });

    return res;
}

std::set<std::string> load_stopwords(std::istream& stopwords) {
    std::set<std::string> res;

    std::transform(
        std::istream_iterator<std::string>{stopwords},
        std::istream_iterator<std::string>{}, std::inserter(res, res.end()), to_lowercase
    );
    
    return res; 
}

std::map<std::string, int> count_words(std::istream& document, const std::set<std::string>& stopwords) {
    std::map<std::string, int> counts;

    std::for_each(std::istream_iterator<std::string>{document}, std::istream_iterator<std::string>{}, [&](std::string word) {
        word = to_lowercase(word);
        if (!stopwords.contains(word)) {
            ++counts[word];
        }
    }
    );
    return counts;
}

void output_word_counts(const std::map<std::string, int>& word_counts, std::ostream& output)
{
    for (const auto& entry : word_counts) {
        output << entry.first << " " << entry.second  << '\n';
    }
}
