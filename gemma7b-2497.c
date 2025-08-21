//Gemma-7B DATASET v1.0 Category: Color Code Converter ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLOR_CODE 256

typedef struct ColorCode
{
    int red;
    int green;
    int blue;
    int alpha;
} ColorCode;

void convert_color_code(char *color_code, ColorCode *color_code_out)
{
    char *rgb_ptr = strchr(color_code, '(');
    char *rgb_values = strchr(rgb_ptr, ')');

    int red = atoi(rgb_ptr + 1);
    int green = atoi(rgb_values - 2);
    int blue = atoi(rgb_values - 1);
    int alpha = 255;

    if (rgb_values)
    {
        alpha = atoi(rgb_values + 1);
    }

    color_code_out->red = red;
    color_code_out->green = green;
    color_code_out->blue = blue;
    color_code_out->alpha = alpha;
}

int main()
{
    ColorCode color_code;

    char *color_code_str = "rgb(255, 255, 255)";

    convert_color_code(color_code_str, &color_code);

    printf("Red: %d\n", color_code.red);
    printf("Green: %d\n", color_code.green);
    printf("Blue: %d\n", color_code.blue);
    printf("Alpha: %d\n", color_code.alpha);

    return 0;
}