#include "fileIOs_wordPairs.h"
#include <filesystem>
#include <format>
#include <fstream>
#include <iostream>
#include <regex>
#include <set>
#include <vector>
#include <utility>
using std::cout, std::endl;


namespace NS_WORD_PAIRS {
    void sentenceSplitter(std::string &text, std::vector<std::string> &sentences) {
        // apply pattern to text to find matches, then push the matches into the vector
        std::regex pattern(R"([A-Za-z0-9]+[^.\n?]*)");
        for (std::sregex_iterator it(text.begin(), text.end(), pattern), end; it != end; ++it) {
            sentences.push_back(it->str());
        }
    }

    void wordpairMapping(vector<string> &sentences, map<pair<string, string>, int> &frequencies) {
        // regex each sentence to get a list of unique words, convert each word to lowercase, then map the word-pairs to frequencies
        std::regex pattern(R"([A-Za-z0-9]+[^\s.]*)");
        for (string sentence: sentences) {
            std::set<string> words_set;
            vector<string> words_vector;

            for (std::sregex_iterator it(sentence.begin(), sentence.end(), pattern), end; it != end; ++it) {
                string word = it->str();
                for (char &c: word) {
                    c = tolower(c);
                }
                words_set.insert(word);
            }

            //convert to a vector to travel linearly
            for (const string &word: words_set) {
                words_vector.push_back(word);
            }

            for (int i = 0; i < words_vector.size(); i++) {
                for (int j = i + 1; j < words_vector.size(); j++) {
                    // make a new pair
                    pair<string, string> word_pair = {words_vector[i], words_vector[j]};
                    // tries to increment, else inserts the pair
                    frequencies[word_pair]++;
                }
            }
        }
    }

    void freqWordpairMmap(const map<pair<string, string>, int> &wordpairFreq_map,
                          multimap<int, pair<string, string> > &freqWordpair_mmap) {
        // swap the pairs and frequencies
        for (const auto &key: wordpairFreq_map) {
            freqWordpair_mmap.insert({key.second, key.first});
        }
    }

    void printWordpairs(multimap<int, pair<string, string> > &freqWordpair_multimap, string outFname, int topCnt,
                        int botCnt) {
        // create a file containing a subset of the frequency/pair entries
        std::ofstream file(outFname);
        if (!file) {
            std::cerr << "Error opening output files.\n";
            return;
        }

        int mmap_index = 0;
        for (auto it = freqWordpair_multimap.rbegin(); it != (freqWordpair_multimap.rend()); it++) {
            if (mmap_index > topCnt - 1) {
                break;
            }
            file << std::format("{}: <{}, {}>\n", it->first, it->second.first, it->second.second);
            mmap_index++;
        }

        mmap_index = 0;
        for (auto const &entry: freqWordpair_multimap) {
            if (mmap_index > botCnt - 1) {
                break;
            }
            file << std::format("{}: <{}, {}>\n", entry.first, entry.second.first, entry.second.second);
            mmap_index++;
        }

        file.close();
    }
}
