//Gemma-7B DATASET v1.0 Category: Color Code Converter ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLOR_CODE 10

typedef struct ColorCode
{
    int r;
    int g;
    int b;
    int a;
} ColorCode;

ColorCode convert_color_code(char *color_code)
{
    ColorCode color_code_obj;

    // Validate the color code
    if (strlen(color_code) < 3)
    {
        printf("Error: Invalid color code.\n");
        exit(1);
    }

    // Extract the RGB values
    char *r_str = strchr(color_code, ',');
    char *g_str = strchr(r_str + 1, ',');
    char *b_str = strchr(g_str + 1, ')');

    color_code_obj.r = atoi(r_str);
    color_code_obj.g = atoi(g_str);
    color_code_obj.b = atoi(b_str);
    color_code_obj.a = 255;

    return color_code_obj;
}

int main()
{
    char *color_code = "rgb(255, 0, 0)";
    ColorCode color_code_obj = convert_color_code(color_code);

    printf("Red: %d\n", color_code_obj.r);
    printf("Green: %d\n", color_code_obj.g);
    printf("Blue: %d\n", color_code_obj.b);
    printf("Alpha: %d\n", color_code_obj.a);

    return 0;
}