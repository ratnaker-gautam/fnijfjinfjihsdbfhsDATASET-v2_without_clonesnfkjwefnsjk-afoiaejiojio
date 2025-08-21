//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert Hex to RGB
void hexToRgb(char* hex, int* r, int* g, int* b) {
    if (hex[0] == '#')
        hex++;

    sscanf(hex, "%02x%02x%02x", r, g, b);
}

// Function to convert RGB to Hex
void rgbToHex(int r, int g, int b, char* hex) {
    sprintf(hex, "#%02x%02x%02x", r, g, b);
}

// Function to display color values in a statistical format
void displayColorStatistics(int r, int g, int b) {
    printf("Color Statistics:\n");
    printf("Red Component: %d\n", r);
    printf("Green Component: %d\n", g);
    printf("Blue Component: %d\n", b);

    int total = r + g + b;
    printf("Total Value: %d\n", total);
    printf("Average Value: %.2f\n", total / 3.0);
}

// Function to print a welcome message
void printWelcomeMessage() {
    printf("Welcome to the Color Code Converter!\n");
    printf("You can convert between Hexadecimal color codes and RGB colors.\n");
    printf("Example: \n");
    printf("Hex to RGB: #1a2b3c -> (26, 43, 60)\n");
    printf("RGB to Hex: (26, 43, 60) -> #1a2b3c\n");
}

// Main function
int main() {
    char hex[8];
    char hexResult[8];
    int r, g, b;
    int choice;

    printWelcomeMessage();

    while (1) {
        printf("\nChoose an option:\n");
        printf("1. Convert Hex to RGB\n");
        printf("2. Convert RGB to Hex\n");
        printf("0. Exit\n");
        printf("Your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter Hex color code (e.g., #FFFFFF): ");
                scanf("%s", hex);
                hexToRgb(hex, &r, &g, &b);
                printf("Converted RGB color: (%d, %d, %d)\n", r, g, b);
                displayColorStatistics(r, g, b);
                break;

            case 2:
                printf("Enter RGB color values (e.g., 255 255 255): ");
                scanf("%d %d %d", &r, &g, &b);
                rgbToHex(r, g, b, hexResult);
                printf("Converted Hex color: %s\n", hexResult);
                break;

            case 0:
                printf("Exiting the program. Thank you for using the Color Code Converter!\n");
                exit(0);
                break;

            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    }

    return 0;
}