//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1000

// Function to convert RGB color code to hexadecimal format
void rgbToHex(int r, int g, int b, char* hex) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

// Function to convert hexadecimal color code to RGB format
void hexToRgb(char* hex, int* r, int* g, int* b) {
    if (strlen(hex)!= 7 || hex[0]!= '#') {
        *r = 0;
        *g = 0;
        *b = 0;
        return;
    }

    char red[3] = {hex[1], hex[2], '\0'};
    char green[3] = {hex[3], hex[4], '\0'};
    char blue[3] = {hex[5], hex[6], '\0'};

    *r = strtol(red, NULL, 16);
    *g = strtol(green, NULL, 16);
    *b = strtol(blue, NULL, 16);
}

// Function to validate input color code
int isValidColorCode(char* code) {
    if (strlen(code)!= 7 || code[0]!= '#') {
        return 0;
    }

    for (int i = 1; i < 7; i++) {
        if (!isxdigit(code[i])) {
            return 0;
        }
    }

    return 1;
}

int main() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH];

    printf("Enter a color code (RGB or hexadecimal): ");
    fgets(input, MAX_LENGTH, stdin);

    if (isValidColorCode(input)) {
        int r, g, b;
        hexToRgb(input, &r, &g, &b);
        rgbToHex(r, g, b, output);
        printf("The equivalent hexadecimal color code is: %s\n", output);
    } else {
        printf("Invalid color code.\n");
    }

    return 0;
}