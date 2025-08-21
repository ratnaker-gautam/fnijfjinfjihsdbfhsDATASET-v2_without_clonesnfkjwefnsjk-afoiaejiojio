//Gemma-7B DATASET v1.0 Category: Color Code Converter ; Style: complete
#include <stdio.h>
#include <stdlib.h>

#define MAX_COLOR_CODE_LENGTH 20

typedef struct ColorCode
{
    char r;
    char g;
    char b;
    char a;
} ColorCode;

ColorCode convert_color_code(char *color_code)
{
    ColorCode color_code_obj;
    char *p = color_code;
    char r, g, b, a;

    // Extract the red value
    r = atoi(p);
    p++;

    // Extract the green value
    g = atoi(p);
    p++;

    // Extract the blue value
    b = atoi(p);
    p++;

    // Extract the alpha value (optional)
    if (p)
    {
        a = atoi(p);
    }
    else
    {
        a = 255;
    }

    color_code_obj.r = r;
    color_code_obj.g = g;
    color_code_obj.b = b;
    color_code_obj.a = a;

    return color_code_obj;
}

int main()
{
    char *color_code = "RGB(255, 255, 255)";
    ColorCode color_code_obj = convert_color_code(color_code);

    printf("Red: %d\n", color_code_obj.r);
    printf("Green: %d\n", color_code_obj.g);
    printf("Blue: %d\n", color_code_obj.b);
    printf("Alpha: %d\n", color_code_obj.a);

    return 0;
}