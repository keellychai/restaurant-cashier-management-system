#ifndef MENUITEM_H
#define MENUITEM_H

#include <string>

struct MenuItem {
    int id;
    std::string name;
    std::string category;
    double price;

    MenuItem() : id(0), price(0.0) {}
    MenuItem(int i, const std::string& n, const std::string& c, double p)
        : id(i), name(n), category(c), price(p) {}
};

#endif
