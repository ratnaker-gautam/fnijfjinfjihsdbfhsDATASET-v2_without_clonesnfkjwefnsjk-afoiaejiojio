//Gemma-7B DATASET v1.0 Category: Color Code Converter ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLOR_CODE 255

typedef struct ColorCode
{
    int red;
    int green;
    int blue;
    int alpha;
} ColorCode;

ColorCode ConvertColorCode(char *colorCode)
{
    ColorCode colorCodeStruct;
    char *p = colorCode;
    char delimiter[] = ",";

    // Extract the red value
    colorCodeStruct.red = atoi(strtok(p, delimiter));

    // Extract the green value
    colorCodeStruct.green = atoi(strtok(NULL, delimiter));

    // Extract the blue value
    colorCodeStruct.blue = atoi(strtok(NULL, delimiter));

    // Extract the alpha value
    if (strchr(p, ')') != NULL)
    {
        colorCodeStruct.alpha = atoi(strtok(NULL, ")"));
    }
    else
    {
        colorCodeStruct.alpha = 255;
    }

    return colorCodeStruct;
}

int main()
{
    char colorCode[] = "RGB(255, 255, 255), A(25)";
    ColorCode colorCodeStruct = ConvertColorCode(colorCode);

    printf("Red: %d\n", colorCodeStruct.red);
    printf("Green: %d\n", colorCodeStruct.green);
    printf("Blue: %d\n", colorCodeStruct.blue);
    printf("Alpha: %d\n", colorCodeStruct.alpha);

    return 0;
}