//Gemma-7B DATASET v1.0 Category: Color Code Converter ; Style: optimized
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

Color convert_color(char *color_code)
{
    Color color;
    char *p = color_code;

    // Strip leading and trailing spaces
    while (*p == ' ' || *p == '\t')
    {
        p++;
    }

    // Extract RGB values
    color.red = atoi(p);
    p += 2;
    color.green = atoi(p);
    p += 2;
    color.blue = atoi(p);

    // Set alpha to 255 if not specified
    if (p + 2 < color_code)
    {
        color.alpha = 255;
    }
    else
    {
        color.alpha = atoi(p + 2);
    }

    return color;
}

int main()
{
    char *color_code = "RGB 255, 255, 255";
    Color color = convert_color(color_code);

    printf("Red: %d\n", color.red);
    printf("Green: %d\n", color.green);
    printf("Blue: %d\n", color.blue);
    printf("Alpha: %d\n", color.alpha);

    return 0;
}