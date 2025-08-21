//Gemma-7B DATASET v1.0 Category: Color Code Converter ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>

#define MAX_COLORS 10

typedef struct Color
{
    int r;
    int g;
    int b;
} Color;

Color convert_color(char *color_code)
{
    Color color;

    switch (color_code[0])
    {
        case 'r':
            color.r = strtol(color_code + 1, NULL, 10);
            color.g = 0;
            color.b = 0;
            break;
        case 'g':
            color.r = 0;
            color.g = strtol(color_code + 1, NULL, 10);
            color.b = 0;
            break;
        case 'b':
            color.r = 0;
            color.g = 0;
            color.b = strtol(color_code + 1, NULL, 10);
            break;
        case 'c':
            color.r = strtol(color_code + 1, NULL, 10);
            color.g = strtol(color_code + 3, NULL, 10);
            color.b = strtol(color_code + 5, NULL, 10);
            break;
        default:
            color.r = -1;
            color.g = -1;
            color.b = -1;
            break;
    }

    return color;
}

int main()
{
    char *color_code = "rgb(255, 255, 255)";
    Color color = convert_color(color_code);

    if (color.r == -1 || color.g == -1 || color.b == -1)
    {
        printf("Error converting color code.\n");
    }
    else
    {
        printf("Red: %d\n", color.r);
        printf("Green: %d\n", color.g);
        printf("Blue: %d\n", color.b);
    }

    return 0;
}