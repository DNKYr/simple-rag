#ifndef MULTIMAP_H
#define MULTIMAP_H

#include "provided.h"
#include <list>
#include <string>

class Multimap : public MultimapBase {
  public:
    // Nested Iterator class
    class Iterator : public MultimapBase::IteratorBase {
      public:
        Iterator(std::list<std::string>::const_iterator iter,
                 std::list<std::string>::const_iterator lastIter);
        Iterator(const Iterator &other);

        virtual bool next(std::string &value);

      private:
        std::list<std::string>::const_iterator m_iter;
        std::list<std::string>::const_iterator m_endIter;
    };

    Multimap();
    virtual ~Multimap();
    virtual void put(const std::string &key, const std::string &value);
    virtual MultimapBase::IteratorBase *get(const std::string &key) const;
    virtual bool empty() const;
    virtual int size() const;

  private:
    std::string m_key;
    std::list<std::string> m_values;
    Multimap *m_left;
    Multimap *m_right;
};

#endif // MULTIMAP_H
