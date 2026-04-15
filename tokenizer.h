#ifndef TOKENIZER_H
#define TOKENIZER_H

#include "provided.h"
#include <string>
#include <vector>

class Tokenizer : public TokenizerBase {
  public:
    Tokenizer();
    virtual void tokenize(const std::string &input);
    virtual bool next(std::string &token);

  private:
    std::vector<std::string> m_tokens;
    std::vector<std::string>::const_iterator m_iter;
};

#endif // TOKENIZER_H
