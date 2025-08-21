//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function Prototypes
void rgbToHex(int r, int g, int b, char *hex);
void hexToRgb(char *hex, int *r, int *g, int *b);
void displayMenu();
void executeConversion(int choice);
void handleErrors(int r, int g, int b, char *hex);

// Main function
int main() {
    int choice;

    // Display the menu to the user
    do {
        displayMenu();
        printf("Enter your choice (1-3 or 0 to exit): ");
        scanf("%d", &choice);
        executeConversion(choice);
    } while (choice != 0);
    
    return 0;
}

// Function to display the conversion menu
void displayMenu() {
    printf("\n=== Color Code Converter ===\n");
    printf("1. RGB to Hex\n");
    printf("2. Hex to RGB\n");
    printf("0. Exit\n");
}

// Function to execute the conversion based on user choice
void executeConversion(int choice) {
    if (choice == 1) {
        int r, g, b;
        printf("Enter R (0-255): ");
        scanf("%d", &r);
        printf("Enter G (0-255): ");
        scanf("%d", &g);
        printf("Enter B (0-255): ");
        scanf("%d", &b);

        handleErrors(r, g, b, NULL);

        char hex[8];
        rgbToHex(r, g, b, hex);
        printf("Hex Code: %s\n", hex);
    }
    else if (choice == 2) {
        char hex[8];
        int r, g, b;
        printf("Enter Hex Code (e.g., #FF5733): ");
        scanf("%s", hex);

        handleErrors(-1, -1, -1, hex);

        hexToRgb(hex, &r, &g, &b);
        printf("RGB Values: R=%d, G=%d, B=%d\n", r, g, b);
    }
    else if (choice != 0) {
        printf("Invalid choice! Please try again.\n");
    }
}

// Function to convert RGB to hex
void rgbToHex(int r, int g, int b, char *hex) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

// Function to convert hex to RGB
void hexToRgb(char *hex, int *r, int *g, int *b) {
    if (hex[0] == '#') {
        hex++;
    }
    sscanf(hex, "%02X%02X%02X", r, g, b);
}

// Function to validate input and handle errors
void handleErrors(int r, int g, int b, char *hex) {
    if (r >= 0 && r > 255) {
        fprintf(stderr, "Error: R value must be between 0 and 255.\n");
        exit(EXIT_FAILURE);
    }
    if (g >= 0 && g > 255) {
        fprintf(stderr, "Error: G value must be between 0 and 255.\n");
        exit(EXIT_FAILURE);
    }
    if (b >= 0 && b > 255) {
        fprintf(stderr, "Error: B value must be between 0 and 255.\n");
        exit(EXIT_FAILURE);
    }
    if (hex != NULL) {
        if (strlen(hex) != 7 || hex[0] != '#' || 
            strspn(hex + 1, "0123456789ABCDEFabcdef") != 6) {
            fprintf(stderr, "Error: Invalid Hex Format. Correct format: #RRGGBB\n");
            exit(EXIT_FAILURE);
        }
    }
}