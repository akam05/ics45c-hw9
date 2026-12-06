#include <cctype>
#include <algorithm>
#include <fstream>
#include <iterator>
#include <ranges>

#include "map_array.hpp"
#include "set_list.hpp"

using namespace std;

string to_lowercase(const string& str){
    std::string res = str;

    std::transform(
        res.begin(),
        res.end(),
        res.begin(),
        [](unsigned char ch) {
            return static_cast<char>(std::tolower(ch));
        }
    );

    return res;
}

SetList<string> load_stopwords(istream& stopwords) {
    SetList<std::string> res;

    std::for_each(
        std::istream_iterator<std::string>{stopwords},
        std::istream_iterator<std::string>{},
        [&res](const std::string& word) {
            res.insert(to_lowercase(word));
        }
    );

    return res;
}

MapArray<string, int> count_words(istream& document, SetList<string>& stopwords) {
    MapArray<std::string, int> counts;

    std::for_each(
        std::istream_iterator<std::string>{document},
        std::istream_iterator<std::string>{},
        [&counts, &stopwords](const std::string& word) {
            auto lowercase = to_lowercase(word);

            if (!stopwords.contains(lowercase)) {
                counts[lowercase] = counts[lowercase] + 1;
            }
        }
    );
    return counts;
}
void output_word_counts(MapArray<string, int>& word_counts, ostream& output) {
    std::for_each(
        word_counts.begin(),
        word_counts.end(),
        [&output](const auto& entry) {
            output << entry.first << " " << entry.second << '\n';
        }
    };
}

int main() {
    ifstream stopwords_file{"stopwords.txt"};
    ifstream document{"sample_doc.txt"};
    ofstream output{"frequency.txt"};

    auto stopwords = load_stopwords(stopwords_file);
    auto word_counts = count_words(document, stopwords);
    output_word_counts(word_counts, output);
}
    