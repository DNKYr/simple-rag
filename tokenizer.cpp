#include "tokenizer.h"
#include <cctype>
#include <string>

Tokenizer::Tokenizer() {}

void Tokenizer::tokenize(const std::string &input) {
    m_tokens.clear();
    std::string s;
    for (int i = 0; i < input.length(); ++i) {
        if (std::isalpha(input[i])) {
            s += std::tolower(input[i]);
        } else if (std::isdigit(input[i])) {
            s += input[i];
        } else if (s.length() != 0) {
            m_tokens.push_back(s);
            s = "";
        }
    }
    m_iter = m_tokens.begin();
}

bool Tokenizer::next(std::string &token) {
    if (m_iter == m_tokens.end()) {
        return false;
    }

    token = *m_iter;
    m_iter++;
    return true;
}
