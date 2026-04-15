#include "multimap.h"
#include "provided.h"
#include <list>
#include <string>

Multimap::Iterator::Iterator(std::list<std::string>::const_iterator iter,
                             std::list<std::string>::const_iterator lastIter) {
    m_iter = iter;
    m_endIter = lastIter;
}

bool Multimap::Iterator::next(std::string &value) {
    if (m_iter == m_endIter) {
        return false;
    }

    value = *m_iter;
    m_iter++;
    return true;
}

Multimap::Multimap() : m_left(nullptr), m_right(nullptr) {}

Multimap::~Multimap() {
    delete m_left;
    delete m_right;
}

void Multimap::put(const std::string &key, const std::string &value) {
    if (m_values.empty()) {
        m_key = key;
        m_values.push_back(value);
        return;
    }
    if (key == m_key) {
        for (auto m_value : m_values) {
            if (value == m_value) {
                return;
            }
        }
        m_values.push_back(value);
        return;
    }
    if (key < m_key) {

        if (m_left == nullptr) {
            m_left = new Multimap();
        }

        m_left->put(key, value);
        return;
    }
    if (key > m_key) {

        if (m_right == nullptr) {
            m_right = new Multimap();
        }

        m_right->put(key, value);
        return;
    }
}

MultimapBase::IteratorBase *Multimap::get(const std::string &key) const {
    if (key == m_key) {
        return new Iterator(m_values.begin(), m_values.end());
    }
    if (key < m_key && m_left != nullptr) {
        return m_left->get(key);
    }
    if (key > m_key && m_right != nullptr) {
        return m_right->get(key);
    }

    return new Iterator(m_values.end(), m_values.end());
}

bool Multimap::empty() const { return size() == 0; }

int Multimap::size() const {
    int size = m_values.size();
    if (m_left != nullptr) {
        size += m_left->size();
    }

    if (m_right != nullptr) {
        size += m_right->size();
    }
    return size;
}
