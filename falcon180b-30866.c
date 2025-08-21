//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COLOR_CODE_LENGTH 7

// Function to validate hexadecimal color code
int is_valid_hex_color_code(char *color_code) {
    // Check if the length of the color code is valid
    if (strlen(color_code)!= MAX_COLOR_CODE_LENGTH) {
        return 0;
    }

    // Check if the color code starts with '#'
    if (color_code[0]!= '#') {
        return 0;
    }

    // Check if the remainder of the color code consists of hexadecimal characters
    for (int i = 1; i < strlen(color_code); i++) {
        if (!isxdigit(color_code[i])) {
            return 0;
        }
    }

    return 1;
}

// Function to convert hexadecimal color code to RGB values
void hex_to_rgb(char *hex_color_code, int *red, int *green, int *blue) {
    // Remove the '#' character from the beginning of the hex color code
    hex_color_code++;

    // Convert the hexadecimal color code to RGB values
    sscanf(hex_color_code, "%02x%02x%02x", red, green, blue);
}

// Function to print RGB values
void print_rgb(int red, int green, int blue) {
    printf("RGB: %d, %d, %d\n", red, green, blue);
}

// Function to print usage instructions
void print_usage() {
    printf("Usage:./color_code_converter <hex_color_code>\n");
}

int main(int argc, char *argv[]) {
    // Check if the correct number of arguments were provided
    if (argc!= 2) {
        print_usage();
        return 1;
    }

    // Convert the hexadecimal color code to RGB values
    char hex_color_code[MAX_COLOR_CODE_LENGTH + 1] = {0};
    strncpy(hex_color_code, argv[1], MAX_COLOR_CODE_LENGTH);
    int red, green, blue;
    hex_to_rgb(hex_color_code, &red, &green, &blue);

    // Print the RGB values
    print_rgb(red, green, blue);

    return 0;
}