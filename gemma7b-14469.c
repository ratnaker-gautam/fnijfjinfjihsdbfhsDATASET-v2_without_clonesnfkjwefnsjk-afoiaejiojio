//Gemma-7B DATASET v1.0 Category: Color Code Converter ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLOR_CODE 10

typedef struct ColorCode
{
    int red;
    int green;
    int blue;
    int alpha;
} ColorCode;

ColorCode convertColorCode(char *colorCode)
{
    ColorCode colorCodeStruct;
    char *rgbStr;
    char *alphaStr;
    int rgbVal;
    int alphaVal;

    rgbStr = strstr(colorCode, "rgb");
    alphaStr = strstr(colorCode, "a");

    if (rgbStr)
    {
        rgbVal = atoi(rgbStr + 4);
        colorCodeStruct.red = rgbVal;
    }

    if (alphaStr)
    {
        alphaVal = atoi(alphaStr + 2);
        colorCodeStruct.alpha = alphaVal;
    }

    return colorCodeStruct;
}

int main()
{
    char *colorCode = "rgb 255, 255, 255 a 100";
    ColorCode colorCodeStruct = convertColorCode(colorCode);

    printf("Red: %d\n", colorCodeStruct.red);
    printf("Green: %d\n", colorCodeStruct.green);
    printf("Blue: %d\n", colorCodeStruct.blue);
    printf("Alpha: %d\n", colorCodeStruct.alpha);

    return 0;
}