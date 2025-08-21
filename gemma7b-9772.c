//Gemma-7B DATASET v1.0 Category: Color Code Converter ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef PROTECTED_CODE_H
#define PROTECTED_CODE_H

typedef struct Color
{
    int red;
    int green;
    int blue;
    int alpha;
} Color;

Color ConvertColor(char *color_code);

#endif // PROTECTED_CODE_H

Color ConvertColor(char *color_code)
{
    Color color;
    char *rgb_string, *alpha_string;
    int rgb_values[3], alpha_value;

    rgb_string = strstr(color_code, "rgb(");
    alpha_string = strstr(color_code, "a)");

    if (rgb_string)
    {
        rgb_values[0] = atoi(rgb_string + 4);
        rgb_values[1] = atoi(rgb_string + 6);
        rgb_values[2] = atoi(rgb_string + 8);
    }

    if (alpha_string)
    {
        alpha_value = atoi(alpha_string + 1) * 255;
        color.alpha = alpha_value;
    }

    color.red = rgb_values[0];
    color.green = rgb_values[1];
    color.blue = rgb_values[2];

    return color;
}

int main()
{
    char *color_code = "rgb(255, 255, 255) a(25)";
    Color color = ConvertColor(color_code);

    printf("Red: %d, Green: %d, Blue: %d, Alpha: %d\n", color.red, color.green, color.blue, color.alpha);

    return 0;
}