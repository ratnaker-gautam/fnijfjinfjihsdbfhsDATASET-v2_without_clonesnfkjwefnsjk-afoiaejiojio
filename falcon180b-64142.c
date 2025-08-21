//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert RGB to hex
void rgbToHex(int r, int g, int b, char* hex) {
    sprintf(hex, "#%02x%02x%02x", r, g, b);
}

// Function to convert hex to RGB
void hexToRgb(char* hex, int* r, int* g, int* b) {
    if (strlen(hex)!= 7 || hex[0]!= '#') {
        *r = 0;
        *g = 0;
        *b = 0;
        return;
    }

    char rgb[7];
    strncpy(rgb, hex + 1, 6);
    rgb[6] = '\0';

    sscanf(rgb, "%02x%02x%02x", r, g, b);
}

int main() {
    char input[100];
    char output[9];

    printf("Enter a color code (RGB or HEX): ");
    scanf("%s", input);

    // Check if input is in RGB format
    if (strlen(input) == 6 && input[0] == 'R' && input[1] == 'G' && input[2] == 'B' &&
        input[3] >= '0' && input[3] <= '9' && input[4] >= '0' && input[4] <= '9' &&
        input[5] >= '0' && input[5] <= '9') {
        int r, g, b;
        sscanf(input, "RGB(%d,%d,%d)", &r, &g, &b);
        rgbToHex(r, g, b, output);
        printf("HEX code: %s\n", output);
    }
    // Check if input is in HEX format
    else if (strlen(input) == 7 && input[0] == '#') {
        int r, g, b;
        hexToRgb(input, &r, &g, &b);
        printf("RGB code: (%d,%d,%d)\n", r, g, b);
    }
    else {
        printf("Invalid color code.\n");
    }

    return 0;
}