#ifndef AGENT_H
#define AGENT_H

#include "provided.h"
#include <set>
#include <string>
#include <vector>

class Agent : public AgentBase {
  public:
    Agent(const IndexBase &index);
    ~Agent();
    virtual bool load_prompts(const std::string &terms_file,
                              const std::string &summarize_file);
    virtual bool query(const std::string &question, std::string &answer);

  private:
    const IndexBase &m_index;
    // TODO: add additional private members
    std::string m_terms;
    std::string m_summarize;
};

#endif // AGENT_H
