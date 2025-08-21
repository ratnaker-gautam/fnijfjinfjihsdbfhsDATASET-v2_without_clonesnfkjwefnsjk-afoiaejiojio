//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define color code formats
#define RGB_FORMAT "RGB (%d, %d, %d)"
#define HEX_FORMAT "#%02X%02X%02X"

// Function prototypes
void rgb_to_hex(int r, int g, int b, char* hex);
void hex_to_rgb(char* hex, int* r, int* g, int* b);

int main() {
    // Prompt user for input color code
    char input_code[20];
    printf("Enter a color code in RGB or HEX format:\n");
    scanf("%s", input_code);

    // Convert input color code to RGB format
    int r, g, b;
    if (strncmp(input_code, "RGB", 3) == 0) {
        sscanf(input_code, RGB_FORMAT, &r, &g, &b);
    } else if (strncmp(input_code, "#", 1) == 0) {
        hex_to_rgb(input_code, &r, &g, &b);
    } else {
        printf("Invalid color code format.\n");
        return 1;
    }

    // Convert RGB to HEX format
    char output_code[10];
    rgb_to_hex(r, g, b, output_code);

    // Print output color code
    printf("HEX format: %s\n", output_code);

    return 0;
}

// Function to convert RGB to HEX format
void rgb_to_hex(int r, int g, int b, char* hex) {
    sprintf(hex, HEX_FORMAT, r, g, b);
}

// Function to convert HEX to RGB format
void hex_to_rgb(char* hex, int* r, int* g, int* b) {
    if (strlen(hex)!= 7) {
        *r = *g = *b = 0;
        return;
    }

    sscanf(hex, HEX_FORMAT, r, g, b);
}