//Gemma-7B DATASET v1.0 Category: Color Code Converter ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLOR_CODE 256

typedef struct Color
{
    int red;
    int green;
    int blue;
    int alpha;
} Color;

Color convert_color_code(char *code)
{
    Color color;

    // Extract the RGB values from the code
    char *rgb_values = strchr(code, ',');
    if (rgb_values)
    {
        rgb_values++;
        color.red = atoi(rgb_values);
    }

    // Extract the alpha value from the code
    char *alpha_value = strchr(rgb_values, ',');
    if (alpha_value)
    {
        alpha_value++;
        color.alpha = atoi(alpha_value);
    }

    // Initialize the remaining values
    color.green = 0;
    color.blue = 0;

    return color;
}

int main()
{
    char *code = "rgb(255, 255, 255), a(255)";

    Color color = convert_color_code(code);

    printf("Red: %d\n", color.red);
    printf("Green: %d\n", color.green);
    printf("Blue: %d\n", color.blue);
    printf("Alpha: %d\n", color.alpha);

    return 0;
}