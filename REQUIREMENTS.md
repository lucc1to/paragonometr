# Wymagania systemowe i biblioteki dla projektu Paragonometr

# 1. Kompilator i narzędzia budowania:
cmake większy niż 3.10
g++ >= 7.0
C++17

# 2. Biblioteki zewnętrzne (zależności pkg-config):
tesseract (silnik OCR wraz z pakietem językowym 'pol')
leptonica (biblioteka do przetwarzania obrazów)

# --- Instrukcja instalacji zależności ---
# Linux
 sudo apt update
 sudo apt install build-essential cmake pkg-config libtesseract-dev tesseract-ocr-pol libleptonica-dev
