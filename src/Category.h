#ifndef CATEGORY_H
#define CATEGORY_H

enum Category
{
    DRINKS = 0,
    FRUITS = 1,
    VEGETABLES = 2,
    MEAT = 3,
    DAIRY = 4,
    BREAD = 5,
    SWEETS = 6,
    CHEMISTRY = 7,
    ALCOHOL = 8,
    SNACKS = 9,
    OTHER = 10
};

const int CATEGORY_COUNT = 11;

inline const char *getCategoryName(int cat)
{
    const char *names[CATEGORY_COUNT] = {
        "Napoje", "Owoce", "Warzywa", "Mieso",
        "Nabial", "Pieczywo", "Slodycze", "Chemia",
        "Alkohol", "Przekaski", "Inne"};

    if (cat < 0 || cat >= CATEGORY_COUNT)
        return "Inne";

    return names[cat];
}

#endif