#include "Category.h"
#include "Categorizer.h"
#include "OcrScanner.h"
#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <sstream>

class Item
{
public:
    std::string name;
    double unitPrice;
    int quantity;
    int category;
};

std::string toLowerCase(const std::string &s)
{
    std::string result = s;
    for (size_t i = 0; i < result.length(); i++)
    {
        if (result[i] >= 'A' && result[i] <= 'Z')
            result[i] = result[i] + 32;
    }
    return result;
}

bool isExitCommand(const std::string &text)
{
    std::string s = toLowerCase(text);
    return (s == "koniec" || s == "quit" || s == "end" || s == "wyjdz" || s == "exit");
}

double convertToDouble(std::string text)
{
    for (size_t i = 0; i < text.length(); ++i)
    {
        if (text[i] == ',')
            text[i] = '.';
    }
    return std::stod(text);
}

void printItemList(const std::vector<Item> &list)
{
    std::cout << "\n--- LISTA ZAKUPOW ---\n";
    std::cout << std::fixed << std::setprecision(2);
    for (size_t i = 0; i < list.size(); ++i)
    {
        const Item &item = list[i];
        std::cout << "  " << (i + 1) << ". " << item.name << " x" << item.quantity
                  << " @ " << item.unitPrice << " = " << item.unitPrice * item.quantity << " PLN"
                  << "  [" << getCategoryName(item.category) << "]\n";
    }
}

void printCategorySummary(const std::vector<Item> &list)
{
    double categorySums[CATEGORY_COUNT] = {0.0};
    double totalSum = 0.0;
    int totalItemsCount = 0;

    for (size_t i = 0; i < list.size(); i++)
    {
        const Item &item = list[i];
        double cost = item.unitPrice * item.quantity;
        categorySums[item.category] += cost;
        totalSum += cost;
        totalItemsCount += item.quantity;
    }

    std::cout << "\n--- PODSUMOWANIE WYDATKOW WEDLUG KATEGORII ---\n";
    for (int i = 0; i < CATEGORY_COUNT; ++i)
    {
        if (categorySums[i] > 0)
        {
            double percentage = (categorySums[i] / totalSum) * 100.0;
            std::cout << "  " << std::left << std::setw(15) << getCategoryName(i) << ": "
                      << std::right << std::setw(6) << categorySums[i] << " PLN ("
                      << std::setprecision(1) << percentage << "%)\n";
            std::cout << std::setprecision(2);
        }
    }
    std::cout << "\n-----------------------------------------\n";
    std::cout << "RAZEM WYDANO: " << totalSum << " PLN\n";
    std::cout << "LACZNA ILOSC SZTUK: " << totalItemsCount << "\n";
    std::cout << "-----------------------------------------\n";
}

void processOcrText(const std::string &rawText, const FileCategorizer &categorizer, std::vector<Item> &shoppingList)
{
    std::stringstream textStream(rawText);
    std::string line;

    std::cout << "\n--- ROZPOCZYNAMY ANALIZE OCR ---\n";

    while (std::getline(textStream, line))
    {
        if (line.length() < 3)
            continue;

        std::string testLine = toLowerCase(line);
        for (size_t i = 0; i < testLine.length(); ++i)
        {
            if (testLine[i] == 'z' || testLine[i] == 'a' || testLine[i] == 'c' || testLine[i] == 'e' || testLine[i] == 'l' || testLine[i] == 'n' || testLine[i] == 'o' || testLine[i] == 's')
            {
            }
        }

        if (testLine.find("sum") != std::string::npos ||
            testLine.find("sur") != std::string::npos ||
            testLine.find("sprzed") != std::string::npos ||
            testLine.find("spred") != std::string::npos ||
            testLine.find("ptu") != std::string::npos ||
            testLine.find("pdu") != std::string::npos ||
            testLine.find("gotow") != std::string::npos ||
            testLine.find("zaplat") != std::string::npos ||
            testLine.find("zapł") != std::string::npos ||
            testLine.find("reszt") != std::string::npos ||
            testLine.find("paragon") != std::string::npos ||
            testLine.find("faktura") != std::string::npos ||
            testLine.find("nip") != std::string::npos)
        {
            continue;
        }

        int cat = categorizer.categorizeProduct(line);
        if (cat == -1)
        {
            continue;
        }

        std::stringstream lineStream(line);
        std::string word;
        std::string itemName = "";
        double price = 0.0;

        while (lineStream >> word)
        {
            std::string cleanWord = word;
            // Czyszczenie znaków ktore nie sa znakami typu 3.67D na 3.67
            while (!cleanWord.empty() && !isdigit(cleanWord.back()) && cleanWord.back() != ',' && cleanWord.back() != '.')
            {
                cleanWord.pop_back();
            }
            while (!cleanWord.empty() && !isdigit(cleanWord.front()) && cleanWord.front() != ',' && cleanWord.front() != '.')
            {
                cleanWord.erase(cleanWord.begin());
            }

            if (!cleanWord.empty() && isdigit(cleanWord[0]) && (cleanWord.find(',') != std::string::npos || cleanWord.find('.') != std::string::npos))
            {
                if (cleanWord.find('%') == std::string::npos)
                {
                    double parsedPrice = convertToDouble(cleanWord);
                    if (parsedPrice > price)
                    {
                        price = parsedPrice;
                    }
                }
            }
            else
            {
                // Ignorujemy mnożniki typu np x5.67 oraz pojedyncze litery VAT np (A, B)
                if (word.length() > 1 && word.find('x') == std::string::npos)
                {
                    if (!itemName.empty())
                        itemName += " ";
                    itemName += word;
                }
            }
        }

        if (price > 0.0 && !itemName.empty())
        {
            Item newItem{itemName, price, 1, cat};
            shoppingList.push_back(newItem);
            std::cout << "Znalaziono: " << itemName << " | Cena: " << price << " PLN | Kat: " << getCategoryName(cat) << "\n";
        }
    }
    std::cout << "--- ZAKONCZONO ANALIZE OCR ---\n";
}

int main(int argc, char *argv[])
{
    if (argc > 1 && (std::string(argv[1]) == "--help" || std::string(argv[1]) == "-h"))
    {
        std::cout << "=====================================================================\n";
        std::cout << "                      PARAGONOMETR - HELP (POMOC)                    \n";
        std::cout << "=====================================================================\n\n";
        std::cout << "OPIS PROGRAMU:\n";
        std::cout << "  Aplikacja sluzy do szybkiej analizy wydatkow z paragonow sklepowych.\n";
        std::cout << "  Umozliwia automatyczne lub reczne wprowadzanie pozycji, przypisuje\n";
        std::cout << "  je do odpowiednich kategorii i generuje koncowe podsumowanie.\n\n";
        std::cout << "SPOSOB UZYCIA:\n";
        std::cout << "  ./paragonometr [opcja]\n\n";
        std::cout << "OPCJE:\n";
        std::cout << "  -h, --help              Wyswietla ten ekran pomocy i konczy program.\n\n";
        std::cout << "TRYBY DZIALANIA (wybierane po uruchomieniu):\n";
        std::cout << "  1. Reczny (klawiatura)  - Pozwala na reczne wpisywanie nazwy produktu, ceny oraz ilosci sztuk krok po kroku. Komendy zakonczenia: 'koniec', 'exit', 'quit'.\n";
        std::cout << "  2. OCR (Zdjecie)        - Automatycznie skanuje i analizuje tekst ze zdjecia paragonu (format JPG/PNG) przy uzyciu Tesseract OCR. Wymaga podania poprawnej sciezki do pliku.\n";
        std::cout << "WYMAGANE PLIKI I KONFIGURACJA:\n";
        std::cout << "  * keywords.txt          - Baza slow kluczowych sluzaca do kategoryzacji. Musi znajdowac sie w tym samym katalogu co program.\n";
        std::cout << "  * pol.traineddata       - Wymagany plik jezykowy Tesseract OCR dla jezyka polskiego zainstalowany w systemie operacyjnym.\n";

        return 0;
    }

    std::string configPath = "keywords.txt";
    FileCategorizer categorizer(configPath);
    std::vector<Item> shoppingList;

    std::cout << "\n=========================================\n";
    std::cout << "           PARAGONOMETR - ETAP 2   \n";
    std::cout << "=========================================\n";
    std::cout << "Wybierz tryb wprowadzania:\n";
    std::cout << "1. Recznie (klawiatura)\n";
    std::cout << "2. Wczytaj zdjecie paragonu (OCR)\n";
    std::cout << "Wybor: ";

    std::string mode;
    std::getline(std::cin, mode);

    if (mode == "2")
    {
        std::cout << "Podaj sciezke do zdjecia (np. paragon.jpg): ";
        std::string imgPath;
        std::getline(std::cin, imgPath);

        OcrScanner scanner;
        std::cout << "Przetwarzanie obrazu ... \n";
        std::string rawText = scanner.scanReceipt(imgPath);

        if (rawText.empty())
        {
            std::cout << "Nie udalo sie odczytac tekstu ze zdjecia.\n";
        }
        else
        {
            processOcrText(rawText, categorizer, shoppingList);
        }
    }
    else
    {
        std::cout << "Wpisz nazwe produktu, cene i ilosc. Napisz 'koniec' aby zakonczyc.\n\n";
        while (true)
        {
            std::string name;
            std::cout << "Nazwa produktu (lub 'koniec'): ";
            std::getline(std::cin, name);

            if (name.empty() || isExitCommand(name))
                break;
            std::string priceStr;
            std::cout << "Cena za sztuke (PLN): ";
            std::getline(std::cin, priceStr);
            double price = convertToDouble(priceStr);

            std::string quantityStr;
            std::cout << "Ilosc: ";
            std::getline(std::cin, quantityStr);
            int quantity = 1;
            try
            {
                if (!quantityStr.empty())
                    quantity = std::stoi(quantityStr);
            }
            catch (...)
            {
                quantity = 1;
            }

            if (quantity <= 0)
                quantity = 0;

            int category = categorizer.categorizeProduct(name);
            Item newItem{name, price, quantity, category};
            shoppingList.push_back(newItem);
            std::cout << "  >> Dodano: " << name << " (" << getCategoryName(category) << ")\n\n";
        }
    }

    if (shoppingList.empty())
    {
        std::cout << "\nKoszyk jest pusty.\n";
    }
    else
    {
        printItemList(shoppingList);
        printCategorySummary(shoppingList);
    }
    return 0;
}