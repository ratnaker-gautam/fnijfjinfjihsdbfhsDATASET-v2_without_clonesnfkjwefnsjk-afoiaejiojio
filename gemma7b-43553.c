//Gemma-7B DATASET v1.0 Category: Color Code Converter ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Color
{
    int red;
    int green;
    int blue;
    int alpha;
} Color;

Color convert_color(char *color_str)
{
    Color color;
    char *rgb_str, *alpha_str;
    int rgb_values[3], alpha_value;

    // Parse the color string
    rgb_str = strchr(color_str, '(');
    rgb_str++;
    alpha_str = strchr(rgb_str, ')');
    rgb_values[0] = atoi(rgb_str);
    rgb_values[1] = atoi(rgb_str + 1);
    rgb_values[2] = atoi(rgb_str + 2);

    // Parse the alpha value (optional)
    if (alpha_str)
    {
        alpha_value = atoi(alpha_str + 1);
        color.alpha = alpha_value;
    }
    else
    {
        color.alpha = 255;
    }

    color.red = rgb_values[0];
    color.green = rgb_values[1];
    color.blue = rgb_values[2];

    return color;
}

int main()
{
    char *color_str = "rgb(255, 0, 0)";
    Color color = convert_color(color_str);

    printf("Red: %d\n", color.red);
    printf("Green: %d\n", color.green);
    printf("Blue: %d\n", color.blue);
    printf("Alpha: %d\n", color.alpha);

    return 0;
}