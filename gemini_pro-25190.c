//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

// Function to get the hexadecimal value of a character
int hexval(char c) {
    if (c >= '0' && c <= '9') {
        return c - '0';
    } else if (c >= 'a' && c <= 'f') {
        return c - 'a' + 10;
    } else if (c >= 'A' && c <= 'F') {
        return c - 'A' + 10;
    } else {
        return -1;
    }
}

// Function to convert a hexadecimal string to RGB values
void hex2rgb(char *hex, int *r, int *g, int *b) {
    if (hex[0] != '#' || strlen(hex) != 7) {
        *r = *g = *b = -1;
        return;
    }
    *r = hexval(hex[1]) * 16 + hexval(hex[2]);
    *g = hexval(hex[3]) * 16 + hexval(hex[4]);
    *b = hexval(hex[5]) * 16 + hexval(hex[6]);
}

// Function to convert RGB values to a hexadecimal string
char *rgb2hex(int r, int g, int b) {
    char *hex = malloc(7);
    sprintf(hex, "#%02x%02x%02x", r, g, b);
    return hex;
}

int main() {
    char *hex = "#FF0000";
    int r, g, b;
    hex2rgb(hex, &r, &g, &b);
    printf("Hex: %s, RGB: (%d, %d, %d)\n", hex, r, g, b);

    r = 255;
    g = 0;
    b = 0;
    char *newhex = rgb2hex(r, g, b);
    printf("RGB: (%d, %d, %d), Hex: %s\n", r, g, b, newhex);

    free(newhex);
    return 0;
}