//Gemma-7B DATASET v1.0 Category: Color Code Converter ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

#define MAX_COLORS 10

typedef struct Color
{
    int r;
    int g;
    int b;
} Color;

Color convert_color(char *color_name)
{
    Color color;

    switch (color_name[0])
    {
        case 'R':
            color.r = 255;
            color.g = 0;
            color.b = 0;
            break;
        case 'G':
            color.r = 0;
            color.g = 255;
            color.b = 0;
            break;
        case 'B':
            color.r = 0;
            color.g = 0;
            color.b = 255;
            break;
        case 'Y':
            color.r = 255;
            color.g = 255;
            color.b = 0;
            break;
        case 'C':
            color.r = 255;
            color.g = 255;
            color.b = 255;
            break;
        default:
            printf("Invalid color name.\n");
            exit(1);
    }

    return color;
}

int main()
{
    char *color_name = "Red";
    Color color = convert_color(color_name);

    printf("Red color is: (%d, %d, %d)\n", color.r, color.g, color.b);

    return 0;
}