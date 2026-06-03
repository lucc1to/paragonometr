#include "Categorizer.h"
#include <fstream>
#include <iostream>
#include <sstream>

FileCategorizer::FileCategorizer(const std::string &path)
{
    keywords.resize(CATEGORY_COUNT);
    loadDatabase(path);
}

int FileCategorizer::categoryToEnum(const std::string &name) const
{
    if (name == "NAPOJE")
        return DRINKS;
    if (name == "OWOCE")
        return FRUITS;
    if (name == "WARZYWA")
        return VEGETABLES;
    if (name == "MIESO")
        return MEAT;
    if (name == "NABIAL")
        return DAIRY;
    if (name == "PIECZYWO")
        return BREAD;
    if (name == "SLODYCZE")
        return SWEETS;
    if (name == "CHEMIA")
        return CHEMISTRY;
    if (name == "ALKOHOL")
        return ALCOHOL;
    if (name == "PRZEKASKI")
        return SNACKS;
    return -1;
}

void FileCategorizer::loadDatabase(const std::string &path)
{
    std::ifstream file(path);
    if (!file.is_open())
    {
        std::cout << "Nie udalo sie otworzyc pliku\n ";
        return;
    }

    std::string line;
    while (std::getline(file, line))
    {
        if (line.empty())
            continue;
        std::stringstream ss(line);
        std::string categoryName;
        ss >> categoryName;

        int cat = categoryToEnum(categoryName);
        if (cat != -1)
        {
            std::string word;
            while (ss >> word)
            {
                keywords[cat].push_back(removePolishAccents(word));
            }
        }
    }
    file.close();
}

std::string FileCategorizer::removePolishAccents(const std::string &input) const
{
    std::string result = input;
    for (size_t i = 0; i < result.length(); i++)
    {
        if (result[i] >= 'A' && result[i] <= 'Z')
            result[i] = result[i] + 32;
    }

    const std::vector<std::string> polish = {"ą", "ć", "ę", "ł", "ń", "ó", "ś", "ź", "ż"};
    const std::vector<char> english = {'a', 'c', 'e', 'l', 'n', 'o', 's', 'z', 'z'};

    for (size_t i = 0; i < polish.size(); ++i)
    {
        size_t pos = result.find(polish[i]);
        while (pos != std::string::npos)
        {
            result.replace(pos, polish[i].length(), 1, english[i]);
            pos = result.find(polish[i], pos + 1);
        }
    }
    return result;
}

int FileCategorizer::categorizeProduct(const std::string &productName) const
{
    std::string cleanName = removePolishAccents(productName);
    int bestCategory = -1;
    size_t maxWordLength = 0;

    for (int cat = 0; cat < OTHER; ++cat)
    {
        for (size_t i = 0; i < keywords[cat].size(); i++)
        {
            std::string kw = keywords[cat][i];
            if (cleanName.find(kw) != std::string::npos)
            {
                if (kw.length() > maxWordLength)
                {
                    maxWordLength = kw.length();
                    bestCategory = cat;
                }
            }
        }
    }
    return bestCategory;
}