//Gemma-7B DATASET v1.0 Category: Color Code Converter ; Style: sophisticated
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
    char *rgb = strchr(colorCode, '(');
    char *alpha = strchr(colorCode, ')');

    if (rgb)
    {
        rgb++;
        colorCodeStruct.red = atoi(rgb);
    }
    else
    {
        colorCodeStruct.red = 0;
    }

    if (alpha)
    {
        alpha++;
        colorCodeStruct.alpha = atoi(alpha);
    }
    else
    {
        colorCodeStruct.alpha = 255;
    }

    colorCodeStruct.green = 0;
    colorCodeStruct.blue = 0;

    return colorCodeStruct;
}

int main()
{
    char *colorCode = "rgb(255, 255, 255)";
    ColorCode colorCodeStruct = convertColorCode(colorCode);

    printf("Red: %d\n", colorCodeStruct.red);
    printf("Green: %d\n", colorCodeStruct.green);
    printf("Blue: %d\n", colorCodeStruct.blue);
    printf("Alpha: %d\n", colorCodeStruct.alpha);

    return 0;
}