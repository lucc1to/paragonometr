#ifndef OCRSCANNER_H
#define OCRSCANNER_H

#include <string>

class OcrScanner
{
public:
    std::string scanReceipt(const std::string &imagePath) const;
};

#endif // OCRSCANNER_H