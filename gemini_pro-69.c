//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the color codes
#define BLACK       0
#define RED         1
#define GREEN       2
#define YELLOW      3
#define BLUE        4
#define MAGENTA     5
#define CYAN        6
#define WHITE       7

// Define the color names
char *color_names[] = {
    "BLACK",
    "RED",
    "GREEN",
    "YELLOW",
    "BLUE",
    "MAGENTA",
    "CYAN",
    "WHITE"
};

// Convert a color code to a color name
char *color_code_to_name(int color_code) {
    if (color_code < 0 || color_code > 7) {
        return "INVALID COLOR CODE";
    }

    return color_names[color_code];
}

// Convert a color name to a color code
int color_name_to_code(char *color_name) {
    for (int i = 0; i < 8; i++) {
        if (strcmp(color_name, color_names[i]) == 0) {
            return i;
        }
    }

    return -1;
}

// Print the color codes and names
void print_color_codes_and_names() {
    printf("Color Codes and Names:\n");
    for (int i = 0; i < 8; i++) {
        printf("%d %s\n", i, color_names[i]);
    }
}

// Convert a color code to a hex code
char *color_code_to_hex(int color_code) {
    char *hex_codes[] = {
        "000000",
        "FF0000",
        "00FF00",
        "FFFF00",
        "0000FF",
        "FF00FF",
        "00FFFF",
        "FFFFFF"
    };

    if (color_code < 0 || color_code > 7) {
        return "INVALID COLOR CODE";
    }

    return hex_codes[color_code];
}

// Print the color codes and hex codes
void print_color_codes_and_hex_codes() {
    printf("Color Codes and Hex Codes:\n");
    for (int i = 0; i < 8; i++) {
        printf("%d %s\n", i, color_code_to_hex(i));
    }
}

// Main function
int main() {
    // Print the color codes and names
    print_color_codes_and_names();

    // Print the color codes and hex codes
    print_color_codes_and_hex_codes();

    // Convert a color code to a color name
    int color_code = 3;
    char *color_name = color_code_to_name(color_code);
    printf("Color code %d is %s\n", color_code, color_name);

    // Convert a color name to a color code
    char *color_name2 = "BLUE";
    int color_code2 = color_name_to_code(color_name2);
    printf("Color name %s is color code %d\n", color_name2, color_code2);

    return 0;
}