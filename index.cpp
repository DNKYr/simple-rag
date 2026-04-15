#include "index.h"
#include "multimap.h"
#include "provided.h"
#include "tokenizer.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <iterator>
#include <set>
#include <string>
#include <vector>

Index::Index() : m_indexs(create_multimap()) {}

Index::~Index() { delete m_indexs; }

int Index::build_index(const std::string &path) {
    int numOfFiles = 0;
    std::vector<std::string> filesPath = get_filenames(path);

    for (auto filePath : filesPath) {
        if (addToIndexs(filePath)) {
            numOfFiles++;
        }
    }

    return numOfFiles;
}

void Index::add_doc(const std::string &doc_file) { addToIndexs(doc_file); }

std::vector<std::string>
Index::query(const std::vector<std::string> &terms) const {
    std::set<std::string> result;
    bool first = true;
    for (auto term : terms) {

        MultimapBase::IteratorBase *iter = m_indexs->get(term);
        if (first) {
            first = false;
            std::string s;
            while (iter->next(s)) {
                result.insert(s);
            }
        } else {
            std::string s;
            std::set<std::string> intersected;
            while (iter->next(s)) {
                if (result.count(s)) {
                    intersected.insert(s);
                }
            }
            result = intersected;
        }
        delete iter;
    }
    std::vector<std::string> res;
    res.assign(result.begin(), result.end());
    return res;
}

bool Index::addToIndexs(std::string filePath) {

    std::string line;
    std::ifstream infile(filePath);

    if (!infile) {
        std::cerr << "Error reading file " << filePath << std::endl;
        return false;
    }

    TokenizerBase *tokenizer = create_tokenizer();
    while (std::getline(infile, line)) {
        tokenizer->tokenize(line);

        std::string token;
        while (tokenizer->next(token)) {
            m_indexs->put(token, filePath);
        }
    }
    delete tokenizer;
    std::cerr << "Done reading: " << filePath << std::endl;
    return true;
}
