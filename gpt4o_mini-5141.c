//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function prototypes
void rgbToHex(int r, int g, int b, char* hexColor);
void hexToRgb(const char* hexColor, int* r, int* g, int* b);
void showMenu();
void errorMessage(const char* msg);

// Main function - the heart of the program
int main() {
    int choice;
    char hexColor[7];
    int r, g, b;

    // Opening the portal to the colorful universe
    printf("***************************************\n");
    printf("*      Welcome to Color Transform!    *\n");
    printf("***************************************\n");

    do {
        showMenu();
        printf("Choose an option (1-3): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: // RGB to Hex
                printf("Enter RGB values (0-255):\n");
                printf("Red (R): ");
                scanf("%d", &r);
                printf("Green (G): ");
                scanf("%d", &g);
                printf("Blue (B): ");
                scanf("%d", &b);

                if (r < 0 || g < 0 || b < 0 || r > 255 || g > 255 || b > 255) {
                    errorMessage("Invalid RGB values! Please use values between 0 and 255.");
                    break;
                }

                rgbToHex(r, g, b, hexColor);
                printf("The Hex color code is: #%s\n", hexColor);
                break;

            case 2: // Hex to RGB
                printf("Enter Hex Color Code (without #): ");
                scanf("%s", hexColor);

                if (strlen(hexColor) != 6 || strspn(hexColor, "0123456789ABCDEFabcdef") != 6) {
                    errorMessage("Invalid Hex code! Please enter a valid 6-digit Hex code.");
                    break;
                }

                hexToRgb(hexColor, &r, &g, &b);
                printf("The RGB values are: R: %d, G: %d, B: %d\n", r, g, b);
                break;

            case 3: // Exit
                printf("Thank you for visiting the Color Transform!\n");
                break;

            default:
                errorMessage("Invalid option! Please select between 1 and 3.");
                break;
        }

    } while (choice != 3);

    return 0;
}

// Function to convert RGB to Hex
void rgbToHex(int r, int g, int b, char* hexColor) {
    sprintf(hexColor, "%02X%02X%02X", r, g, b);
}

// Function to convert Hex to RGB
void hexToRgb(const char* hexColor, int* r, int* g, int* b) {
    sscanf(hexColor, "%2X%2X%2X", r, g, b);
}

// Function to show the menu
void showMenu() {
    printf("\nMenu:\n");
    printf("1. Convert RGB to Hex\n");
    printf("2. Convert Hex to RGB\n");
    printf("3. Exit\n");
}

// Function to display error messages
void errorMessage(const char* msg) {
    printf("Error: %s\n", msg);
}