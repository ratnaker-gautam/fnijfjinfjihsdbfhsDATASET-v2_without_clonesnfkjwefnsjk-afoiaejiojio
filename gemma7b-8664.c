//Gemma-7B DATASET v1.0 Category: Color Code Converter ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLOR_CODE 10

typedef struct ColorCode {
    char r;
    char g;
    char b;
    char a;
} ColorCode;

ColorCode convert_color_code(char *color_code) {
    ColorCode color_code_obj;
    char *color_code_ptr = color_code;

    // Extract the red value
    color_code_obj.r = strtol(color_code_ptr, NULL, 16);
    color_code_ptr += 3;

    // Extract the green value
    color_code_obj.g = strtol(color_code_ptr, NULL, 16);
    color_code_ptr += 3;

    // Extract the blue value
    color_code_obj.b = strtol(color_code_ptr, NULL, 16);
    color_code_ptr += 3;

    // Extract the alpha value
    if (strlen(color_code) >= MAX_COLOR_CODE) {
        color_code_obj.a = strtol(color_code_ptr, NULL, 16);
    } else {
        color_code_obj.a = 255;
    }

    return color_code_obj;
}

int main() {
    char *color_code = "rgb(255, 255, 255)";
    ColorCode color_code_obj = convert_color_code(color_code);

    printf("Red: %d\n", color_code_obj.r);
    printf("Green: %d\n", color_code_obj.g);
    printf("Blue: %d\n", color_code_obj.b);
    printf("Alpha: %d\n", color_code_obj.a);

    return 0;
}