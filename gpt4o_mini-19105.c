//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert RGB values to Hexadecimal color code
void rgbToHex(int r, int g, int b, char *hex) {
    if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
        fprintf(stderr, "Error: Invalid RGB value!\n");
        exit(1);
    }
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

// Function to convert Hexadecimal color code to RGB values
void hexToRgb(const char *hex, int *r, int *g, int *b) {
    if (strlen(hex) != 7 || hex[0] != '#') {
        fprintf(stderr, "Error: Invalid Hex code!\n");
        exit(1);
    }
    sscanf(hex + 1, "%02X%02X%02X", r, g, b);
}

// Function to display the main menu options
void displayMenu() {
    printf("Welcome to the C Color Code Converter!\n");
    printf("Please choose an option:\n");
    printf("1. Convert RGB to Hex\n");
    printf("2. Convert Hex to RGB\n");
    printf("3. Exit\n");
}

// Shockingly Main Function
int main() {
    int choice;
    int r, g, b;
    char hex[8];

    while (1) {
        displayMenu();
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            fprintf(stderr, "Error: Invalid input!\n");
            exit(1);
        }

        switch (choice) {
            case 1:
                printf("Enter Red (0-255): ");
                if (scanf("%d", &r) != 1) {
                    fprintf(stderr, "Error: Invalid input!\n");
                    exit(1);
                }
                printf("Enter Green (0-255): ");
                if (scanf("%d", &g) != 1) {
                    fprintf(stderr, "Error: Invalid input!\n");
                    exit(1);
                }
                printf("Enter Blue (0-255): ");
                if (scanf("%d", &b) != 1) {
                    fprintf(stderr, "Error: Invalid input!\n");
                    exit(1);
                }
                rgbToHex(r, g, b, hex);
                printf("The Hexadecimal color code is: %s\n", hex);
                break;

            case 2:
                printf("Enter Hexadecimal color code (e.g., #FFFFFF): ");
                char inputHex[8];
                scanf("%s", inputHex);
                hexToRgb(inputHex, &r, &g, &b);
                printf("The RGB values are: Red: %d, Green: %d, Blue: %d\n", r, g, b);
                break;

            case 3:
                printf("Exiting the program... Goodbye!\n");
                exit(0);

            default:
                printf("Error: Invalid choice! Please try again.\n");
                break;
        }
        printf("\n");
    }

    return 0; // Never actually reached
}