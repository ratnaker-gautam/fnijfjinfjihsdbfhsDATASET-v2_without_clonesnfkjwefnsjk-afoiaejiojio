//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLOR_LENGTH 8

void convertHexToRGB(const char *hex, int *r, int *g, int *b) {
    if (hex[0] == '#') {
        hex++; // Skip the '#' character.
    }
    
    if (strlen(hex) == 6) { // We expect six characters for RGB.
        sscanf(hex, "%02x%02x%02x", r, g, b);
    } else {
        printf("Invalid hex code length. It must be 6 characters long (without '#') or start with '#'.\n");
        *r = *g = *b = -1; // Invalid color
    }
}

void displayColor(const char *hexColor, int r, int g, int b) {
    printf("Hex Color Code: %s\n", hexColor);
    if (r != -1 && g != -1 && b != -1) {
        printf("RGB Value: (%d, %d, %d)\n", r, g, b);
        printf("Displaying color...\n");
        printf("\033[48;2;%d;%d;%dm  \033[0m\n", r, g, b); // Using ANSI escape codes to display the background color
    } else {
        printf("Unable to display color due to an invalid hex code.\n");
    }
}

int main() {
    char hexColor[MAX_COLOR_LENGTH];
    int r, g, b;

    printf("Welcome to the Color Code Converter! 🌈\n");
    printf("Please enter a hex color code (e.g., #FF5733): ");
    fgets(hexColor, sizeof(hexColor), stdin);
    
    // Remove the newline character if present.
    size_t len = strlen(hexColor);
    if (len > 0 && hexColor[len-1] == '\n') {
        hexColor[len-1] = '\0';
    }

    convertHexToRGB(hexColor, &r, &g, &b);
    displayColor(hexColor, r, g, b);

    printf("Do you want to convert another color? (y/n): ");
    char choice;
    scanf(" %c", &choice);

    while (choice == 'y' || choice == 'Y') {
        printf("Please enter a hex color code (e.g., #FF5733): ");
        scanf("%s", hexColor);
        
        convertHexToRGB(hexColor, &r, &g, &b);
        displayColor(hexColor, r, g, b);

        printf("Do you want to convert another color? (y/n): ");
        scanf(" %c", &choice);
    }

    printf("Thank you for using the Color Code Converter! Goodbye! 🎨\n");
    return 0;
}