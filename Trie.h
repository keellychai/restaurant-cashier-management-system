#ifndef TRIE_H
#define TRIE_H

#include <string>
#include <vector>
#include <unordered_map>

struct TrieNode {
    std::unordered_map<char, TrieNode*> children;
    bool isEnd;
    int itemId;
    std::string word;
    TrieNode() : isEnd(false), itemId(-1) {}
};

class Trie {
public:
    Trie();
    ~Trie();

    Trie(const Trie&) = delete;
    Trie& operator=(const Trie&) = delete;

    void insert(const std::string& word, int itemId);
    bool search(const std::string& word) const;
    int searchId(const std::string& word) const;
    bool remove(const std::string& word);

    // Returns up to `limit` (name, itemId) pairs starting with the prefix.
    std::vector<std::pair<std::string,int>> autocomplete(const std::string& prefix,
                                                         int limit = 20) const;

    int nodeCount() const { return nodeCount_; }

    static std::string toLower(const std::string& s);

private:
    TrieNode* root_;
    int nodeCount_;
    void destroy(TrieNode* node);
    void collect(TrieNode* node,
                 std::vector<std::pair<std::string,int>>& out,
                 int limit) const;
};

#endif
