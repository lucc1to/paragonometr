#ifndef CATEGORIZER_H
#define CATEGORIZER_H

#include <string>
#include <vector>
#include "Category.h"

class FileCategorizer
{
private:
    std::vector<std::vector<std::string>> keywords;

    std::string removePolishAccents(const std::string &input) const;
    void loadDatabase(const std::string &path);
    int categoryToEnum(const std::string &name) const;

public:
    explicit FileCategorizer(const std::string &path);
    int categorizeProduct(const std::string &productName) const;
};

#endif // CATEGORIZER_H