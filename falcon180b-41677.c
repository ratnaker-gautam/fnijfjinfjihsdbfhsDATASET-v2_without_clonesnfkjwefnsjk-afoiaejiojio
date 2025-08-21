//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CODE_LENGTH 7

// Function to validate if a string is a valid hexadecimal color code
int is_valid_hex_color_code(char* code) {
    int length = strlen(code);
    if (length!= MAX_CODE_LENGTH) {
        return 0;
    }

    for (int i = 0; i < length; i++) {
        if (!isxdigit(code[i])) {
            return 0;
        }
    }

    return 1;
}

// Function to convert a hexadecimal color code to RGB values
void hex_to_rgb(char* hex_code, int* rgb) {
    rgb[0] = 0;
    rgb[1] = 0;
    rgb[2] = 0;

    if (strlen(hex_code) == 4) {
        sscanf(hex_code, "#%02X%02X%02X", &rgb[0], &rgb[1], &rgb[2]);
    } else if (strlen(hex_code) == 7) {
        sscanf(hex_code, "#%02X%02X%02X%02X", &rgb[0], &rgb[1], &rgb[2], &rgb[3]);
        rgb[3] = 255; // Set alpha channel to fully opaque
    }
}

// Function to print a color in the format "R,G,B"
void print_color(int* color) {
    printf("%.2X,%.2X,%.2X", color[0], color[1], color[2]);
}

int main() {
    char hex_code[MAX_CODE_LENGTH + 1];

    // Get user input for a hexadecimal color code
    printf("Enter a hexadecimal color code: ");
    scanf("%s", hex_code);

    // Validate the input
    if (!is_valid_hex_color_code(hex_code)) {
        printf("Invalid hexadecimal color code!\n");
        return 1;
    }

    // Convert the hex color code to RGB values
    int rgb[3];
    hex_to_rgb(hex_code, rgb);

    // Print the converted color in RGB format
    printf("RGB format: ");
    print_color(rgb);
    printf("\n");

    return 0;
}