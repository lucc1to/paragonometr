# Paragonometr 🧾

A C++17 command-line tool that turns shop receipts into a spending breakdown. Enter items by hand or point it at a photo of a receipt — it reads the text with **Tesseract OCR**, assigns each product to a category and prints how much you spent on what..

![Example receipt](paragon1.png)

## Features

- **Two input modes** – manual entry (name, price, quantity) or OCR from a JPG/PNG receipt photo
- **Automatic categorisation** – products are matched against keyword lists in `keywords.txt` (drinks, fruit, vegetables, meat, dairy, bread, sweets, household…)
- **OCR clean-up** – strips noise characters, converts `,` → `.` in prices, skips VAT/tax lines
- **Summary report** – total spend, item count, and each category's share in PLN and %

## Tech stack

C++17 · CMake · Tesseract OCR (Polish language pack) · Leptonica

## Build & run (Ubuntu/Debian)

```bash
sudo apt install build-essential cmake pkg-config libtesseract-dev tesseract-ocr-pol libleptonica-dev

git clone https://github.com/lucc1to/Projekt-Paragonometr.git
cd Projekt-Paragonometr
cmake -S . -B build
cmake --build build
./build/paragonometr          # ./build/paragonometr --help for options
```

Pick `2` and pass `paragon1.png` to try the OCR mode on the sample receipt.

## Project structure

```
src/
├── main.cpp          # CLI, input modes, OCR line parsing, report
├── Categorizer.*     # keyword-based product categorisation
├── Category.h        # category enum and names
└── OcrScanner.*      # Tesseract wrapper
keywords.txt          # category keyword database (editable)
```

## Roadmap

- [ ] Export the report to CSV
- [ ] Better price/name parsing for multi-line receipt items
- [ ] Unit tests for the categoriser and parser

---
Built as a university project (AGH, Computer Science & Intelligent Systems).
