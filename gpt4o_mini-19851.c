//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function prototypes
void rgbToHex(int r, int g, int b, char *hex);
void hexToRgb(const char *hex, int *r, int *g, int *b);
void printMenu();
void convertRgbToHex();
void convertHexToRgb();
void clearInputBuffer();

// Main entry point of the program
int main() {
    int choice;

    while (1) {
        printMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                convertRgbToHex();
                break;
            case 2:
                convertHexToRgb();
                break;
            case 3:
                printf("Exiting the program.\n");
                return 0;
            default:
                printf("Invalid choice, please try again.\n");
        }
    }
    
    return 0;
}

// Function to print the main menu
void printMenu() {
    printf("\nColor Code Converter\n");
    printf("1. RGB to Hex\n");
    printf("2. Hex to RGB\n");
    printf("3. Exit\n");
}

// Function to convert RGB to Hex
void convertRgbToHex() {
    int r, g, b;
    char hex[7]; // 6 characters for hex code + 1 for null terminator

    printf("Enter RGB values (0-255) separated by spaces (R G B): ");
    scanf("%d %d %d", &r, &g, &b);
    
    if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
        printf("Invalid RGB values, please input values between 0 and 255.\n");
        clearInputBuffer();
        return;
    }

    rgbToHex(r, g, b, hex);
    printf("Hex Code: #%s\n", hex);
}

// Function to convert Hex to RGB
void convertHexToRgb() {
    char hex[8]; // 7 characters for hex code + 1 for null terminator
    int r, g, b;

    printf("Enter Hex code (including '#'): ");
    scanf("%s", hex);
    
    // Validate the input hex code
    if (hex[0] != '#' || strlen(hex) != 7) {
        printf("Invalid Hex format. Use format #RRGGBB.\n");
        clearInputBuffer();
        return;
    }

    hexToRgb(hex, &r, &g, &b);
    printf("RGB Values: (%d, %d, %d)\n", r, g, b);
}

// Function to convert RGB to Hexadecimal
void rgbToHex(int r, int g, int b, char *hex) {
    sprintf(hex, "%02X%02X%02X", r, g, b);
}

// Function to convert Hexadecimal to RGB
void hexToRgb(const char *hex, int *r, int *g, int *b) {
    sscanf(hex + 1, "%02X%02X%02X", r, g, b);
}

// Function to clear the input buffer
void clearInputBuffer() {
    while(getchar() != '\n');
}