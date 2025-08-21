//Gemma-7B DATASET v1.0 Category: Color Code Converter ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

#define MAX_COLOR_CODE 256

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

    // Extract the red value from the color code
    color.red = atoi(&color_code[1]);

    // Extract the green value from the color code
    color.green = atoi(&color_code[3]);

    // Extract the blue value from the color code
    color.blue = atoi(&color_code[5]);

    // Extract the alpha value from the color code
    if (color_code[7] != '\0')
    {
        color.alpha = atoi(&color_code[7]);
    }
    else
    {
        color.alpha = 255;
    }

    return color;
}

int main()
{
    char *color_code = "RGB(255, 255, 255)";
    Color color = convert_color(color_code);

    printf("Red: %d\n", color.red);
    printf("Green: %d\n", color.green);
    printf("Blue: %d\n", color.blue);
    printf("Alpha: %d\n", color.alpha);

    return 0;
}