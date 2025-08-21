//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>

// Function Declarations
void rgbToHex(int r, int g, int b, char* hex);
void hexToRgb(const char* hex, int* r, int* g, int* b);
void displayMenu();
void processChoice(int choice);
void handleRgbInput();
void handleHexInput();

// Constants for color conversion
#define MAX_RGB_VALUE 255

int main() {
    int choice;
    while (1) {
        displayMenu();
        printf("Select an option (1-3) or 0 to exit: ");
        scanf("%d", &choice);
        processChoice(choice);
        
        // Adding a neat line break for visibility
        printf("\n=================================\n");
    }
    return 0;
}

// Function to display the menu
void displayMenu() {
    printf("----- Color Code Converter -----\n");
    printf("1. RGB to Hexadecimal\n");
    printf("2. Hexadecimal to RGB\n");
    printf("3. Exit\n");
}

// Function to process user choices
void processChoice(int choice) {
    switch (choice) {
        case 1:
            handleRgbInput();
            break;
        case 2:
            handleHexInput();
            break;
        case 3:
            printf("Exiting the program. Have a colorful day!\n");
            exit(0);
        default:
            printf("Invalid choice, please try again.\n");
            break;
    }
}

// Function to handle RGB input
void handleRgbInput() {
    int r, g, b;
    char hex[8]; // To store the Hex string, including null terminator
    printf("Enter Red (0-255): ");
    scanf("%d", &r);
    printf("Enter Green (0-255): ");
    scanf("%d", &g);
    printf("Enter Blue (0-255): ");
    scanf("%d", &b);

    // Validate RGB values
    if (r < 0 || r > MAX_RGB_VALUE || g < 0 || g > MAX_RGB_VALUE || b < 0 || b > MAX_RGB_VALUE) {
        printf("RGB values should be in the range 0-255. Please try again.\n");
        return;
    }

    rgbToHex(r, g, b, hex);
    printf("Hexadecimal Color Code: %s\n", hex);
}

// Function to handle Hex input
void handleHexInput() {
    char hex[8];
    int r, g, b;
    printf("Enter Hexadecimal Color Code (format #RRGGBB): ");
    scanf("%s", hex);
    
    hexToRgb(hex, &r, &g, &b);
    printf("RGB Color Value: (%d, %d, %d)\n", r, g, b);
}

// Function to convert RGB to Hexadecimal
void rgbToHex(int r, int g, int b, char* hex) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

// Function to convert Hexadecimal to RGB
void hexToRgb(const char* hex, int* r, int* g, int* b) {
    if (sscanf(hex, "#%2x%2x%2x", r, g, b) != 3) {
        printf("Invalid Hex format! Please use #RRGGBB.\n");
        *r = *g = *b = 0; // Set to 0 if formatting fails
    }
}

// Notes on the scope of the program
// This mind-bending program not only converts between color formats
// but also provides interactive input processing, ensuring that
// users are gently guided through the dazzling world of color codes.
// So, step into the chromatic dimension and explore!