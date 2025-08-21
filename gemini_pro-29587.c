//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define COLOR_MAX_LENGTH 7
#define COLOR_MAX_VALUE 255

typedef struct {
    char hex[COLOR_MAX_LENGTH + 1];
    unsigned char r, g, b, a;
} Color;

Color color_create(unsigned char r, unsigned char g, unsigned char b, unsigned char a) {
    Color color;
    color.r = r;
    color.g = g;
    color.b = b;
    color.a = a;
    return color;
}

Color color_from_hex(char *hex) {
    Color color;
    int len = strlen(hex);
    if (len < COLOR_MAX_LENGTH) {
        memset(color.hex, '0', COLOR_MAX_LENGTH - len);
        memcpy(color.hex + (COLOR_MAX_LENGTH - len), hex, len);
    } else {
        memcpy(color.hex, hex, COLOR_MAX_LENGTH);
    }
    sscanf(color.hex, "%2hhx%2hhx%2hhx%2hhx", &color.r, &color.g, &color.b, &color.a);
    return color;
}

char *color_to_hex(Color color) {
    static char hex[COLOR_MAX_LENGTH + 1];
    sprintf(hex, "%02hhx%02hhx%02hhx%02hhx", color.r, color.g, color.b, color.a);
    return hex;
}

int color_compare(Color color1, Color color2) {
    return memcmp(&color1, &color2, sizeof(Color));
}

double color_distance(Color color1, Color color2) {
    double r_diff = color1.r - color2.r;
    double g_diff = color1.g - color2.g;
    double b_diff = color1.b - color2.b;
    double a_diff = color1.a - color2.a;
    return sqrt(r_diff * r_diff + g_diff * g_diff + b_diff * b_diff + a_diff * a_diff);
}

void color_print(Color color) {
    printf("Hex: %s\n", color_to_hex(color));
    printf("RGBA: (%hhu, %hhu, %hhu, %hhu)\n", color.r, color.g, color.b, color.a);
}

int main(int argc, char **argv) {
    Color color1 = color_create(255, 0, 0, 255);
    Color color2 = color_from_hex("ff0000ff");
    Color color3 = color_from_hex("ff00ff00");

    color_print(color1);
    color_print(color2);
    color_print(color3);

    printf("Color1 equals Color2: %s\n", color_compare(color1, color2) == 0 ? "true" : "false");
    printf("Color1 equals Color3: %s\n", color_compare(color1, color3) == 0 ? "true" : "false");

    printf("Distance between Color1 and Color2: %f\n", color_distance(color1, color2));
    printf("Distance between Color1 and Color3: %f\n", color_distance(color1, color3));

    return 0;
}