//Gemma-7B DATASET v1.0 Category: Color Code Converter ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>

#define MAX_COLORS 10

typedef struct Color
{
    int red;
    int green;
    int blue;
    int alpha;
} Color;

Color convert_color(char *color_name)
{
    Color color;

    switch (color_name[0])
    {
        case 'R':
            color.red = 255;
            color.green = 0;
            color.blue = 0;
            color.alpha = 255;
            break;
        case 'G':
            color.red = 0;
            color.green = 255;
            color.blue = 0;
            color.alpha = 255;
            break;
        case 'B':
            color.red = 0;
            color.green = 0;
            color.blue = 255;
            color.alpha = 255;
            break;
        case 'A':
            color.red = 0;
            color.green = 0;
            color.blue = 0;
            color.alpha = 255;
            break;
        default:
            color.red = 0;
            color.green = 0;
            color.blue = 0;
            color.alpha = 0;
    }

    return color;
}

int main()
{
    char *color_name = "Red";
    Color color = convert_color(color_name);

    printf("Red: (%d, %d, %d, %d)\n", color.red, color.green, color.blue, color.alpha);

    return 0;
}