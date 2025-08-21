//Gemma-7B DATASET v1.0 Category: Color Code Converter ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

#define MAX_COLOR_CODE 255

typedef struct Color
{
    int red;
    int green;
    int blue;
    int alpha;
} Color;

void convert_color_code(Color *color, int code)
{
    switch (code)
    {
        case 0:
            color->red = 0;
            color->green = 0;
            color->blue = 0;
            color->alpha = 255;
            break;
        case 1:
            color->red = MAX_COLOR_CODE;
            color->green = 0;
            color->blue = 0;
            color->alpha = 255;
            break;
        case 2:
            color->red = 0;
            color->green = MAX_COLOR_CODE;
            color->blue = 0;
            color->alpha = 255;
            break;
        case 3:
            color->red = 0;
            color->green = 0;
            color->blue = MAX_COLOR_CODE;
            color->alpha = 255;
            break;
        default:
            printf("Invalid color code.\n");
            exit(1);
    }
}

int main()
{
    Color color;

    convert_color_code(&color, 1);

    printf("Red: %d\n", color.red);
    printf("Green: %d\n", color.green);
    printf("Blue: %d\n", color.blue);
    printf("Alpha: %d\n", color.alpha);

    return 0;
}