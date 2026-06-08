#ifndef MENUMANAGER_H
#define MENUMANAGER_H

#include "MenuItem.h"
#include "LinkedList.h"
#include "Trie.h"
#include "HashTable.h"
#include <vector>
#include <string>

class MenuManager {
public:
    MenuManager();

    int addItem(const std::string& name, const std::string& category, double price);
    bool addItemWithId(const MenuItem& item);

    MenuItem* findById(int id);
    const MenuItem* findById(int id) const;
    int findIdByName(const std::string& name) const;

    bool updateItem(int id, const std::string& name, const std::string& category, double price);
    bool deleteItem(int id);

    std::vector<MenuItem> listAll() const;
    std::vector<MenuItem> listByCategory(const std::string& category) const;
    std::vector<std::pair<std::string,int>> autocomplete(const std::string& prefix) const;

    int totalItems() const { return list_.size(); }
    int nextSuggestedId() const { return nextId_; }

    Trie& trie() { return trie_; }
    const Trie& trie() const { return trie_; }
    LinkedList& list() { return list_; }
    const LinkedList& list() const { return list_; }
    MenuHashTable& hash() { return hash_; }
    const MenuHashTable& hash() const { return hash_; }

    void seedDefaults();

private:
    LinkedList list_;
    Trie trie_;
    MenuHashTable hash_;
    int nextId_;
};

#endif
