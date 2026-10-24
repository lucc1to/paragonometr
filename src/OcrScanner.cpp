#include "OcrScanner.h"
#include <iostream>
#include <tesseract/baseapi.h>
#include <leptonica/allheaders.h>

std::string OcrScanner::scanReceipt(const std::string &imagePath) const
{
    tesseract::TessBaseAPI *api = new tesseract::TessBaseAPI();

    if (api->Init(NULL, "pol"))
    {
        std::cout << "Nie udalo sie zainicjalizowac jezyka polskiego.\n";
        delete api;
        return "";
    }

    Pix *image = pixRead(imagePath.c_str());
    if (!image)
    {
        std::cout << "Nie mozna otworzyc pliku zdjecia\n ";
        api->End();
        delete api;
        return "";
    }

    api->SetImage(image);
    char *outText = api->GetUTF8Text();
    std::string result = "";
    if (outText)
    {
        result = std::string(outText);
        delete[] outText;
    }
    api->End();
    delete api;
    pixDestroy(&image);

    return result;
}