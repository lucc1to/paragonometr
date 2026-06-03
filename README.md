# Paragonometr 

Aplikacja konsolowa w C++ służąca do zarządzania wydatkami i analizy zakupów. Program pozwala na wprowadzanie produktów dwoma sposobami: ręcznie poprzez konsolę lub automatycznie, skanując fizyczny paragon ze zdjęcia za pomocą silnika **Tesseract OCR**.

## Funkcje
* **Automatyczna kategoryzacja**: Na podstawie pliku bazowego `keywords.txt` aplikacja przypisuje produkty do odpowiednich kategorii (np. Nabiał, Owoce, Alkohole).
* **Obsługa OCR**: Skanowanie obrazów (JPG/PNG) i automatyczne wyciąganie nazw produktów oraz cen.
* **Czyszczenie danych**: Odporność na błędy odczytu OCR (usuwanie zbędnych znaków, zamiana przecinków na kropki, ignorowanie stawek podatkuw).
* **Podsumowanie**: Generowanie przejrzystego raportu końcowego z procentowym i kwotowym udziałem każdej kategorii w całkowitych wydatkach.

## Wymagania systemowe
* Kompilator C++17
* CMake (w wersji min. 3.10)
* Bibliotekę **Tesseract OCR** wraz z pakietem języka polskiego (`pol.traineddata`)
* Bibliotekę **Leptonica**

## Budowanie projektu

W katalogu głównym projektu wykonaj te komendy:
```bash
mkdir build
cd build
cmake ..
make