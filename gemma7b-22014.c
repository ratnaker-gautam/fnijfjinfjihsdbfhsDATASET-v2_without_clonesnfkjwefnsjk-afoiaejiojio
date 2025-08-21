//Gemma-7B DATASET v1.0 Category: Color Code Converter ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLOR_CODE 10

typedef struct ColorCode
{
    char red[MAX_COLOR_CODE];
    char green[MAX_COLOR_CODE];
    char blue[MAX_COLOR_CODE];
    char alpha[MAX_COLOR_CODE];
} ColorCode;

ColorCode convert_color_code(char *color_code)
{
    ColorCode color_code_struct;

    char *red_ptr = color_code_struct.red;
    char *green_ptr = color_code_struct.green;
    char *blue_ptr = color_code_struct.blue;
    char *alpha_ptr = color_code_struct.alpha;

    int i = 0;
    for (i = 0; i < MAX_COLOR_CODE && color_code[i] != '\0'; i++)
    {
        switch (color_code[i])
        {
            case 'r':
                red_ptr[i] = color_code[i + 1];
                break;
            case 'g':
                green_ptr[i] = color_code[i + 1];
                break;
            case 'b':
                blue_ptr[i] = color_code[i + 1];
                break;
            case 'a':
                alpha_ptr[i] = color_code[i + 1];
                break;
            default:
                break;
        }
    }

    return color_code_struct;
}

int main()
{
    char *color_code = "rgb 255 255 255";
    ColorCode color_code_struct = convert_color_code(color_code);

    printf("Red: %s\n", color_code_struct.red);
    printf("Green: %s\n", color_code_struct.green);
    printf("Blue: %s\n", color_code_struct.blue);
    printf("Alpha: %s\n", color_code_struct.alpha);

    return 0;
}