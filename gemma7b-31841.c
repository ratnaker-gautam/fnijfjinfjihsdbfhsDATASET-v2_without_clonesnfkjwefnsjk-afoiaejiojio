//Gemma-7B DATASET v1.0 Category: Color Code Converter ; Style: optimized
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

ColorCode convert_color_code(char* color_code)
{
    ColorCode color_code_struct;
    char* rgb_code = strstr(color_code, "rgb");
    char* rgba_code = strstr(color_code, "rgba");

    if (rgb_code)
    {
        char* red_str = rgb_code + 4;
        char* green_str = red_str + 1;
        char* blue_str = green_str + 1;

        color_code_struct.red = atoi(red_str);
        color_code_struct.green = atoi(green_str);
        color_code_struct.blue = atoi(blue_str);
        color_code_struct.alpha = 255;
    }
    else if (rgba_code)
    {
        char* red_str = rgba_code + 5;
        char* green_str = red_str + 1;
        char* blue_str = green_str + 1;
        char* alpha_str = blue_str + 1;

        color_code_struct.red = atoi(red_str);
        color_code_struct.green = atoi(green_str);
        color_code_struct.blue = atoi(blue_str);
        color_code_struct.alpha = atoi(alpha_str);
    }
    else
    {
        printf("Error converting color code.\n");
        exit(1);
    }

    return color_code_struct;
}

int main()
{
    char* color_code = "rgb 255, 255, 255";
    ColorCode color_code_struct = convert_color_code(color_code);

    printf("Red: %d\n", color_code_struct.red);
    printf("Green: %d\n", color_code_struct.green);
    printf("Blue: %d\n", color_code_struct.blue);
    printf("Alpha: %d\n", color_code_struct.alpha);

    return 0;
}