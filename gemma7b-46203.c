//Gemma-7B DATASET v1.0 Category: Color Code Converter ; Style: detailed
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
    char *rgb_values = strchr(code, '(');
    rgb_values++;
    char *red_value = strchr(rgb_values, ',');
    color.red = atoi(red_value);

    char *green_value = strchr(red_value + 1, ',');
    color.green = atoi(green_value);

    char *blue_value = strchr(green_value + 1, ')');
    color.blue = atoi(blue_value);

    // Extract the alpha value (optional)
    if (strchr(code, 'a') != NULL)
    {
        char *alpha_value = strchr(code, 'a');
        alpha_value++;
        color.alpha = atoi(alpha_value);
    }

    return color;
}

int main()
{
    char code[] = "rgb(255, 255, 255)";

    Color color = convert_color_code(code);

    printf("Red: %d\n", color.red);
    printf("Green: %d\n", color.green);
    printf("Blue: %d\n", color.blue);
    printf("Alpha: %d\n", color.alpha);

    return 0;
}