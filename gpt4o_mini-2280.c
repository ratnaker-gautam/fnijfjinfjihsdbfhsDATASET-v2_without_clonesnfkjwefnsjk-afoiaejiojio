//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>

// Function Prototypes
void convertRGBToHex(int r, int g, int b);
void convertHexToRGB(char hex[], int *r, int *g, int *b);
void displayMenu();

int main() {
    int choice;
    int r, g, b;
    char hex[7];

    while (1) {
        displayMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1: // RGB to HEX
                printf("Enter RGB values (0-255 for each):\n");
                printf("Red: ");
                scanf("%d", &r);
                printf("Green: ");
                scanf("%d", &g);
                printf("Blue: ");
                scanf("%d", &b);

                // Validate RGB values
                if ((r < 0 || r > 255) || (g < 0 || g > 255) || (b < 0 || b > 255)) {
                    printf("Error: Invalid RGB values. Please enter values between 0 and 255.\n");
                } else {
                    convertRGBToHex(r, g, b);
                }
                break;

            case 2: // HEX to RGB
                printf("Enter HEX code (without #): ");
                scanf("%s", hex);

                // Validate HEX length
                if (strlen(hex) != 6) {
                    printf("Error: Invalid HEX code. Please enter a 6 character code.\n");
                } else {
                    convertHexToRGB(hex, &r, &g, &b);
                    printf("RGB: (%d, %d, %d)\n", r, g, b);
                }
                break;

            case 3: // Exit
                printf("Exiting...\n");
                exit(0);

            default:
                printf("Error: Invalid choice. Please choose again.\n");
        }
    }
    return 0;
}

// Function to convert RGB to HEX
void convertRGBToHex(int r, int g, int b) {
    printf("HEX: #%02X%02X%02X\n", r, g, b);
}

// Function to convert HEX to RGB
void convertHexToRGB(char hex[], int *r, int *g, int *b) {
    sscanf(hex, "%2x%2x%2x", r, g, b);
}

// Function to display the main menu
void displayMenu() {
    printf("\n**** Color Code Converter ****\n");
    printf("1. Convert RGB to HEX\n");
    printf("2. Convert HEX to RGB\n");
    printf("3. Exit\n");
    printf("Choose an option: ");
}