#include "agent.h"
#include "index.h"
#include "provided.h"
#include "tokenizer.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

Agent::Agent(const IndexBase &index) : m_index(index) {}

Agent::~Agent() {
    // TODO: implement
}

bool Agent::load_prompts(const std::string &terms_file,
                         const std::string &summarize_file) {
    std::ifstream term_infile(terms_file);
    std::ifstream summarize_infile(summarize_file);
    if (!term_infile || !summarize_infile) {
        return false;
    }
    std::string s;
    while (std::getline(term_infile, s)) {
        m_terms += s + "\n";
    }
    s = "";
    while (std::getline(summarize_infile, s)) {
        m_summarize += s + "\n";
    }

    return true;
}

bool Agent::query(const std::string &question, std::string &answer) {
    // Step 1
    std::string copy_terms;
    std::ostringstream ossf_terms;
    int b = m_terms.find_first_of('{');
    int e = m_terms.find_first_of('}');
    for (int i = 0; i < b; ++i) {
        ossf_terms << m_terms[i];
    }

    for (int i = 0; i < question.length(); ++i) {
        ossf_terms << question[i];
    }

    for (int i = e + 1; i < m_terms.length(); ++i) {

        ossf_terms << m_terms[i];
    }

    copy_terms = ossf_terms.str();

    std::string response;
    if (!query_llm("terms", copy_terms, response)) {
        return false;
    }

    std::vector<std::vector<std::string>> termGroups;
    std::istringstream iss(response);
    for (std::string line; std::getline(iss, line);) {
        TokenizerBase *tokenizer = create_tokenizer();
        tokenizer->tokenize(line);
        std::vector<std::string> terms;
        std::string term;
        while (tokenizer->next(term)) {
            terms.push_back(term);
        }
        termGroups.push_back(terms);
    }

    // Step 2
    std::set<std::string> allRelatedDocuments;
    for (auto terms_tokenizer : termGroups) {
        std::vector<std::string> documents = m_index.query(terms_tokenizer);
        for (auto document : documents) {
            allRelatedDocuments.insert(document);
        }
    }

    if (allRelatedDocuments.size() == 0) {
        return false;
    }

    // Step 3
    std::string content;

    for (auto documentPath : allRelatedDocuments) {
        std::ifstream infile(documentPath);
        std::string line;
        while (std::getline(infile, line)) {
            content += line + '\n';
        }
    }

    std::string copy_summarize;
    std::ostringstream ossf_summarize;

    int firstOB = m_summarize.find_first_of('{');
    int firstCB = m_summarize.find_first_of('}');
    int lastOB = m_summarize.find_last_of('{');
    int lastCB = m_summarize.find_last_of('}');

    for (int i = 0; i < firstOB; i++) {
        ossf_summarize << m_summarize[i];
    }
    for (int i = 0; i < question.size(); i++) {
        ossf_summarize << question[i];
    }
    for (int i = firstCB + 1; i < lastOB; i++) {
        ossf_summarize << m_summarize[i];
    }
    for (int i = 0; i < content.size(); i++) {
        ossf_summarize << content[i];
    }
    for (int i = lastCB + 1; i < m_summarize.size(); i++) {
        ossf_summarize << m_summarize[i];
    }

    copy_summarize = ossf_summarize.str();
    return query_llm("summarize", copy_summarize, answer);
}
