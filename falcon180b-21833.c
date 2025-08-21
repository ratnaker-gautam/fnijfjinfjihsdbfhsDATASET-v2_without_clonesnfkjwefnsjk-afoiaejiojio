//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert RGB to hexadecimal
void rgb_to_hex(int r, int g, int b, char *hex) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

// Function to convert hexadecimal to RGB
void hex_to_rgb(char *hex, int *r, int *g, int *b) {
    sscanf(hex, "#%02X%02X%02X", r, g, b);
}

// Function to validate hexadecimal input
int is_hex(char *hex) {
    int len = strlen(hex);
    if (len!= 7) {
        return 0;
    }
    for (int i = 0; i < len; i++) {
        char c = hex[i];
        if (!isxdigit(c)) {
            return 0;
        }
    }
    return 1;
}

int main() {
    char input[64];
    char rgb_hex[9];
    char hex_rgb[9];
    int r, g, b;

    printf("Enter a color in RGB format (e.g. 255, 255, 255): ");
    scanf("%s", input);

    // Convert RGB to hexadecimal
    rgb_to_hex(atoi(input), atoi(input), atoi(input), rgb_hex);
    printf("RGB: %s\n", rgb_hex);

    // Convert hexadecimal to RGB
    sscanf(rgb_hex, "#%02X%02X%02X", &r, &g, &b);
    printf("Hex: %d, %d, %d\n", r, g, b);

    // Validate hexadecimal input
    while (1) {
        printf("Enter a color in hexadecimal format (e.g. FFFF00): ");
        scanf("%s", input);
        if (is_hex(input)) {
            break;
        }
        else {
            printf("Invalid input. Please enter a valid hexadecimal color code.\n");
        }
    }

    // Convert hexadecimal to RGB
    sscanf(input, "#%02X%02X%02X", &r, &g, &b);
    hex_to_rgb(input, &r, &g, &b);
    printf("RGB: %d, %d, %d\n", r, g, b);

    return 0;
}