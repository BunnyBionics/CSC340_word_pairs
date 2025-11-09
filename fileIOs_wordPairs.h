#ifndef FILEIOS_WORDPAIRS_H
#define FILEIOS_WORDPAIRS_H
#include <map>
#include <string>
#include <vector>
using std::vector, std::string, std::map, std::pair, std::multimap;

namespace NS_WORD_PAIRS {
    void sentenceSplitter(std::string &text, std::vector<std::string> &sentences);

    void wordpairMapping(vector<string> &sentences, map<pair<string, string>, int> &frequencies);

    void freqWordpairMmap(const map<pair<string, string>, int> &wordpairFreq_map,
                          multimap<int, pair<string, string> > &freqWordpair_mmap);

    void printWordpairs(multimap<int, pair<string, string> > &freqWordpair_multimap, string outFname, int topCnt,
                        int botCnt);
}

#endif //FILEIOS_WORDPAIRS_H
