//Gemma-7B DATASET v1.0 Category: Color Code Converter ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLOR_CODE 10

typedef struct ColorCode
{
    int red;
    int green;
    int blue;
    int alpha;
} ColorCode;

ColorCode convert_color_code(char *color_code)
{
    ColorCode color_code_obj;
    char *red_str, *green_str, *blue_str, *alpha_str;
    int red, green, blue, alpha;

    red_str = strchr(color_code, 'r');
    green_str = strchr(color_code, 'g');
    blue_str = strchr(color_code, 'b');
    alpha_str = strchr(color_code, 'a');

    if (red_str)
    {
        red = atoi(red_str + 1);
    }

    if (green_str)
    {
        green = atoi(green_str + 1);
    }

    if (blue_str)
    {
        blue = atoi(blue_str + 1);
    }

    if (alpha_str)
    {
        alpha = atoi(alpha_str + 1);
    }

    color_code_obj.red = red;
    color_code_obj.green = green;
    color_code_obj.blue = blue;
    color_code_obj.alpha = alpha;

    return color_code_obj;
}

int main()
{
    char *color_code = "rgb 255, 255, 255";
    ColorCode color_code_obj = convert_color_code(color_code);

    printf("Red: %d\n", color_code_obj.red);
    printf("Green: %d\n", color_code_obj.green);
    printf("Blue: %d\n", color_code_obj.blue);
    printf("Alpha: %d\n", color_code_obj.alpha);

    return 0;
}