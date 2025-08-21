//Gemma-7B DATASET v1.0 Category: Color Code Converter ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLOR_CODE 10

typedef struct ColorCode
{
    char red;
    char green;
    char blue;
    char alpha;
} ColorCode;

ColorCode convert_color_code(char *color_code)
{
    ColorCode color_code_obj;

    char *red_str = strchr(color_code, 'r');
    char *green_str = strchr(color_code, 'g');
    char *blue_str = strchr(color_code, 'b');
    char *alpha_str = strchr(color_code, 'a');

    if (red_str)
    {
        color_code_obj.red = atoi(red_str + 1);
    }
    else
    {
        color_code_obj.red = 0;
    }

    if (green_str)
    {
        color_code_obj.green = atoi(green_str + 1);
    }
    else
    {
        color_code_obj.green = 0;
    }

    if (blue_str)
    {
        color_code_obj.blue = atoi(blue_str + 1);
    }
    else
    {
        color_code_obj.blue = 0;
    }

    if (alpha_str)
    {
        color_code_obj.alpha = atoi(alpha_str + 1);
    }
    else
    {
        color_code_obj.alpha = 255;
    }

    return color_code_obj;
}

int main()
{
    char *color_code = "rgb 255, 0, 0";
    ColorCode color_code_obj = convert_color_code(color_code);

    printf("Red: %d\n", color_code_obj.red);
    printf("Green: %d\n", color_code_obj.green);
    printf("Blue: %d\n", color_code_obj.blue);
    printf("Alpha: %d\n", color_code_obj.alpha);

    return 0;
}