//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: automated
#include <stdio.h>
#include <stdlib.h>

#define MAX_COLOR_NAME_LENGTH 20
#define MAX_HEX_LENGTH 8

// Function Prototypes
void rgbToHex(int red, int green, int blue, char* hexColor);
void hexToRgb(const char* hexColor, int* red, int* green, int* blue);
void displayMenu();
void convertRgbToHex();
void convertHexToRgb();
void clearInputBuffer();

int main() {
    int choice;

    do {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        clearInputBuffer();

        switch (choice) {
            case 1:
                convertRgbToHex();
                break;
            case 2:
                convertHexToRgb();
                break;
            case 3:
                printf("Exiting the program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    } while (choice != 3);

    return 0;
}

// Function to display the main menu
void displayMenu() {
    printf("\nColor Code Converter\n");
    printf("1. Convert RGB to HEX\n");
    printf("2. Convert HEX to RGB\n");
    printf("3. Exit\n");
}

// Function to convert RGB to HEX format
void rgbToHex(int red, int green, int blue, char* hexColor) {
    sprintf(hexColor, "#%02X%02X%02X", red, green, blue);
}

// Function to convert HEX to RGB format
void hexToRgb(const char* hexColor, int* red, int* green, int* blue) {
    sscanf(hexColor + 1, "%02X%02X%02X", red, green, blue);
}

// Function to handle RGB to HEX conversion
void convertRgbToHex() {
    int red, green, blue;
    char hexColor[MAX_HEX_LENGTH];

    printf("Enter RGB values (0-255) separated by spaces (e.g., 255 0 0): ");
    scanf("%d %d %d", &red, &green, &blue);
    clearInputBuffer();

    if (red < 0 || red > 255 || green < 0 || green > 255 || blue < 0 || blue > 255) {
        printf("Error: Please enter valid RGB values (0-255).\n");
        return;
    }

    rgbToHex(red, green, blue, hexColor);
    printf("The HEX representation is: %s\n", hexColor);
}

// Function to handle HEX to RGB conversion
void convertHexToRgb() {
    char hexColor[MAX_HEX_LENGTH];
    int red, green, blue;

    printf("Enter HEX color code (e.g., #FF0000): ");
    fgets(hexColor, MAX_HEX_LENGTH, stdin);
    clearInputBuffer();

    if (hexColor[0] != '#' || strlen(hexColor) != 7) {
        printf("Error: Please enter a valid HEX color code (e.g., #FF0000).\n");
        return;
    }

    hexToRgb(hexColor, &red, &green, &blue);
    printf("The RGB representation is: (%d, %d, %d)\n", red, green, blue);
}

// Function to clear input buffer to prevent conflicts with subsequent inputs
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}