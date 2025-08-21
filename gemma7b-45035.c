//Gemma-7B DATASET v1.0 Category: Color Code Converter ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLOR_CODE 10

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

    // Parse the code into RGB and alpha values
    char *rgb_str = strstr(code, "rgb");
    char *alpha_str = strstr(code, "a");

    if (rgb_str)
    {
        char *red_str = rgb_str + 4;
        char *green_str = red_str + 1;
        char *blue_str = green_str + 1;

        color.red = atoi(red_str);
        color.green = atoi(green_str);
        color.blue = atoi(blue_str);
    }

    if (alpha_str)
    {
        char *alpha_value = alpha_str + 3;
        color.alpha = atoi(alpha_value);
    }

    return color;
}

int main()
{
    char *code = "rgb 255, 255, 255 a 100";

    Color color = convert_color_code(code);

    printf("Red: %d\n", color.red);
    printf("Green: %d\n", color.green);
    printf("Blue: %d\n", color.blue);
    printf("Alpha: %d\n", color.alpha);

    return 0;
}