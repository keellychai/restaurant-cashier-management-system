#include "Trie.h"
#include <cctype>

Trie::Trie() : root_(new TrieNode()), nodeCount_(1) {}

Trie::~Trie() { destroy(root_); }

void Trie::destroy(TrieNode* node) {
    if (!node) return;
    for (auto& kv : node->children) destroy(kv.second);
    delete node;
}

std::string Trie::toLower(const std::string& s) {
    std::string r;
    r.reserve(s.size());
    for (char c : s) r.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(c))));
    return r;
}

void Trie::insert(const std::string& word, int itemId) {
    std::string key = toLower(word);
    TrieNode* cur = root_;
    for (char c : key) {
        auto it = cur->children.find(c);
        if (it == cur->children.end()) {
            TrieNode* nn = new TrieNode();
            cur->children.emplace(c, nn);
            ++nodeCount_;
            cur = nn;
        } else {
            cur = it->second;
        }
    }
    cur->isEnd = true;
    cur->itemId = itemId;
    cur->word = word;
}

bool Trie::search(const std::string& word) const {
    return searchId(word) != -1;
}

int Trie::searchId(const std::string& word) const {
    std::string key = toLower(word);
    TrieNode* cur = root_;
    for (char c : key) {
        auto it = cur->children.find(c);
        if (it == cur->children.end()) return -1;
        cur = it->second;
    }
    return cur->isEnd ? cur->itemId : -1;
}

bool Trie::remove(const std::string& word) {
    std::string key = toLower(word);
    TrieNode* cur = root_;
    for (char c : key) {
        auto it = cur->children.find(c);
        if (it == cur->children.end()) return false;
        cur = it->second;
    }
    if (!cur->isEnd) return false;
    cur->isEnd = false;
    cur->itemId = -1;
    cur->word.clear();
    return true;
}

void Trie::collect(TrieNode* node,
                   std::vector<std::pair<std::string,int>>& out,
                   int limit) const {
    if (!node || static_cast<int>(out.size()) >= limit) return;
    if (node->isEnd) out.emplace_back(node->word, node->itemId);
    for (auto& kv : node->children) {
        if (static_cast<int>(out.size()) >= limit) return;
        collect(kv.second, out, limit);
    }
}

std::vector<std::pair<std::string,int>>
Trie::autocomplete(const std::string& prefix, int limit) const {
    std::vector<std::pair<std::string,int>> out;
    std::string key = toLower(prefix);
    TrieNode* cur = root_;
    for (char c : key) {
        auto it = cur->children.find(c);
        if (it == cur->children.end()) return out;
        cur = it->second;
    }
    collect(cur, out, limit);
    return out;
}
