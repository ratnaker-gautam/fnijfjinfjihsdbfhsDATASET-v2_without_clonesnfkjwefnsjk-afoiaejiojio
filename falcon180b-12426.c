//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert RGB to hex
char* rgbToHex(int r, int g, int b) {
    char hex[7];
    sprintf(hex, "#%02X%02X%02X", r, g, b);
    return strdup(hex);
}

// Function to convert hex to RGB
void hexToRgb(char* hex, int* r, int* g, int* b) {
    if (strlen(hex)!= 7) {
        *r = *g = *b = 0;
        return;
    }
    hex[0] = tolower(hex[0]);
    if (hex[0]!= '#') {
        *r = *g = *b = 0;
        return;
    }
    sscanf(hex+1, "%02x%02x%02x", r, g, b);
}

int main() {
    char input[100];
    printf("Enter a color code (RGB or hex): ");
    scanf("%s", input);

    // Convert RGB to hex
    int r, g, b;
    if (sscanf(input, "RGB(%d,%d,%d)", &r, &g, &b) == 3) {
        char* hex = rgbToHex(r, g, b);
        printf("Hex code: %s\n", hex);
        free(hex);
        return 0;
    }

    // Convert hex to RGB
    if (strlen(input) == 7 && input[0] == '#') {
        int hexR, hexG, hexB;
        hexToRgb(input, &hexR, &hexG, &hexB);
        printf("RGB code: (%d,%d,%d)\n", hexR, hexG, hexB);
        return 0;
    }

    printf("Invalid color code.\n");
    return 1;
}