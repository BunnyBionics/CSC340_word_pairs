#include <format>
#include <fstream>
#include <iostream>
#include <vector>
#include "fileIOs_wordPairs.h"
using std::cout, std::string, std::vector, std::endl, std::format;
using namespace NS_WORD_PAIRS;

int main() {
    string text = R"(The first story is about connecting the dots.

I dropped out of Reed College after the first 6 months, but then stayed around as a drop-in for another 18 months or so before I really quit. So why did I drop out?

It started before I was born. My biological mother was a young, unwed college graduate student, and she decided to put me up for adoption. She felt very strongly that I should be adopted by college graduates, so everything was all set for me to be adopted at birth by a lawyer and his wife. Except that when I popped out they decided at the last minute that they really wanted a girl. So my parents, who were on a waiting list, got a call in the middle of the night asking: "We have an unexpected baby boy; do you want him?" They said: "Of course." My biological mother later found out that my mother had never graduated from college and that my father had never graduated from high school. She refused to sign the final adoption papers. She only relented a few months later when my parents promised that I would someday go to college.)";
    vector<string> sentences;
    sentenceSplitter(text, sentences);
    cout << "Test 1: sentenceSplitter\n";
    for (const string &sentence: sentences) {
        cout << "- " << sentence << endl;
    }
    cout << endl;

    vector<string> word_pair_test = {"The first story is about connecting the dots.",
        "The first story is about connecting the dots.","The first story is about connecting the dots."};
    map<pair<string, string>, int> frequency_map;
    wordpairMapping(word_pair_test, frequency_map);
    cout << "Test 2: wordpairMapping\nNumber of word-pairs is: " << frequency_map.size() << endl;
    for (const auto& key: frequency_map) {
        cout << format("<{}, {}>: {}\n", key.first.first , key.first.second, key.second);
    }
    cout << endl;

    cout << "Test 3: freqWordpairMmap\nPrinting first 5 entries\n";
    multimap<int, pair<string, string>> frequency_mmap;
    freqWordpairMmap(frequency_map, frequency_mmap);
    int mmap_index = 0;
    for (auto const& entry: frequency_mmap) {
        if (mmap_index > 4) {
            break;
        }
        cout << format("{}: <{}, {}>\n", entry.first, entry.second.first, entry.second.second);
        mmap_index++;
    }
    cout << endl;
    cout << "Printing first ten from Jobs speech\n";
    map<pair<string, string>, int> frequency_map_full;
    wordpairMapping(sentences, frequency_map_full);
    multimap<int, pair<string, string>> frequency_mmap_full;
    freqWordpairMmap(frequency_map_full, frequency_mmap_full);
    int mmap_full_index = 0;
    for (auto const& entry: frequency_mmap_full) {
        if (mmap_full_index > 10) {
            break;
        }
        cout << format("{}: <{}, {}>\n", entry.first, entry.second.first, entry.second.second);
        mmap_full_index++;
    }
    cout << endl;

    cout << "Test 4: printWordpairs\n";
    cout << "Outputting top five then bottom five from jobs speech to pair_concordance.txt\n";
    printWordpairs(frequency_mmap_full, "pair_concordance.txt", 5, 5);
    std::ifstream file("pair_concordance.txt");
    if (!file.is_open()) {
        std::cerr << "Error opening file" << std::endl;
        return 1;
    }
    string line;
    while (std::getline(file, line)) {
        cout << line << endl;
    }
    file.close();


    return 0;
}
