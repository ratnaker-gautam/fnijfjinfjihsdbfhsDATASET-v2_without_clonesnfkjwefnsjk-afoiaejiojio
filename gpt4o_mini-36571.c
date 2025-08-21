//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_HEX_LENGTH 7 // "#RRGGBB" + '\0'
#define MAX_RGB_LENGTH 3

// Function prototypes
void hexToRgb(const char *hex, int *r, int *g, int *b);
void rgbToHex(int r, int g, int b, char *hex);
int isValidHex(const char *hex);
void getInput(char *input);
int hexToDec(char hex);

int main() {
    char input[20];
    char hex[MAX_HEX_LENGTH];
    int r, g, b;

    printf("Welcome to the Color Code Converter!\n");
    printf("Would you like to convert (1) HEX to RGB or (2) RGB to HEX? (Enter 1 or 2): ");
    
    int choice;
    scanf("%d", &choice);

    if (choice == 1) {
        // HEX to RGB conversion
        printf("Please enter the HEX color code (e.g., #FF5733): ");
        getInput(input);
        
        if (isValidHex(input)) {
            hexToRgb(input, &r, &g, &b);
            printf("The RGB equivalent is: (%d, %d, %d)\n", r, g, b);
        } else {
            printf("Invalid HEX code. Please enter a proper HEX code!\n");
        }

    } else if (choice == 2) {
        // RGB to HEX conversion
        printf("Please enter the RGB values separated by spaces (e.g., 255 87 51): ");
        getInput(input);
        sscanf(input, "%d %d %d", &r, &g, &b);

        if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
            printf("Invalid RGB values. Values should be between 0 and 255!\n");
        } else {
            rgbToHex(r, g, b, hex);
            printf("The HEX equivalent is: %s\n", hex);
        }

    } else {
        printf("Invalid choice. Please run the program again and select either 1 or 2.\n");
    }

    return 0;
}

void getInput(char *input) {
    scanf(" %19[^\n]", input); // Capture input until newline
}

void hexToRgb(const char *hex, int *r, int *g, int *b) {
    sscanf(hex + 1, "%2x%2x%2x", r, g, b); // Convert hex to RGB
}

void rgbToHex(int r, int g, int b, char *hex) {
    sprintf(hex, "#%02X%02X%02X", r, g, b); // Convert RGB to hex
}

int isValidHex(const char *hex) {
    return (hex[0] == '#' && strlen(hex) == 7);
}

int hexToDec(char hex) {
    if (hex >= '0' && hex <= '9') return hex - '0';
    if (hex >= 'A' && hex <= 'F') return hex - 'A' + 10;
    if (hex >= 'a' && hex <= 'f') return hex - 'a' + 10;
    return -1; // Invalid hex character
}