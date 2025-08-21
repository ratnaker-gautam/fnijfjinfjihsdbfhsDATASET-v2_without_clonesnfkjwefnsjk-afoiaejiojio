//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert RGB color code to hexadecimal
char* rgbToHex(int r, int g, int b) {
    char hex[7];
    sprintf(hex, "#%02X%02X%02X", r, g, b);
    return strdup(hex);
}

// Function to convert hexadecimal color code to RGB
void hexToRgb(char* hex, int* r, int* g, int* b) {
    if (strlen(hex)!= 7 || hex[0]!= '#') {
        *r = *g = *b = 0;
        return;
    }
    sscanf(hex + 1, "%02X%02X%02X", r, g, b);
}

// Function to validate a color code
int isValidColorCode(char* colorCode) {
    int len = strlen(colorCode);
    if (len == 6 && colorCode[0] == '#') {
        for (int i = 1; i < len; i++) {
            if (!isxdigit(colorCode[i])) {
                return 0;
            }
        }
        return 1;
    } else if (len == 7 && colorCode[0] == '#') {
        for (int i = 1; i < len; i++) {
            if (!isxdigit(colorCode[i])) {
                return 0;
            }
        }
        return 1;
    } else {
        return 0;
    }
}

int main() {
    char input[100];
    char* output;

    // Get user input
    printf("Enter a color code (in hexadecimal or RGB format): ");
    scanf("%s", input);

    // Validate input
    if (!isValidColorCode(input)) {
        printf("Invalid color code.\n");
        return 1;
    }

    // Convert RGB to hexadecimal
    if (input[0] == '#' && strlen(input) == 7) {
        int r, g, b;
        hexToRgb(input, &r, &g, &b);
        output = rgbToHex(r, g, b);
    } else {
        output = strdup(input);
    }

    // Print result
    printf("Result: %s\n", output);

    return 0;
}