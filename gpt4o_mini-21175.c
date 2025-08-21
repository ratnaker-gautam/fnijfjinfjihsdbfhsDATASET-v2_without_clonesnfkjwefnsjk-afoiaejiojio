//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

// Function to convert RGB to HEX
void rgbToHex(int r, int g, int b, char *hexColor) {
    sprintf(hexColor, "#%02X%02X%02X", r, g, b);
}

// Function to convert HEX to RGB
void hexToRgb(const char *hexColor, int *r, int *g, int *b) {
    sscanf(hexColor + 1, "%02X%02X%02X", r, g, b);
}

// Function to validate HEX color code
int isValidHexColor(const char *hexColor) {
    if (hexColor[0] != '#' || strlen(hexColor) != 7) {
        return 0;
    }
    for (int i = 1; i < 7; i++) {
        if (!((hexColor[i] >= '0' && hexColor[i] <= '9') ||
              (hexColor[i] >= 'A' && hexColor[i] <= 'F') ||
              (hexColor[i] >= 'a' && hexColor[i] <= 'f'))) {
            return 0;
        }
    }
    return 1;
}

// Function to display color conversion menu
void displayMenu() {
    printf("Color Code Converter\n");
    printf("1. Convert RGB to HEX\n");
    printf("2. Convert HEX to RGB\n");
    printf("3. Exit\n");
    printf("Choose an option: ");
}

// Function to convert user input for RGB
void getRgbFromUser(int *r, int *g, int *b) {
    printf("Enter Red (0-255): ");
    scanf("%d", r);
    printf("Enter Green (0-255): ");
    scanf("%d", g);
    printf("Enter Blue (0-255): ");
    scanf("%d", b);
}

// Function to convert user input for HEX
void getHexFromUser(char *hexColor) {
    printf("Enter HEX Color Code (e.g., #FF5733): ");
    scanf("%s", hexColor);
}

// Main conversion loop
int main() {
    int choice;
    char hexColor[MAX_LEN];
    int r, g, b;

    while (1) {
        displayMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1: // Convert RGB to HEX
                getRgbFromUser(&r, &g, &b);
                if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
                    printf("Invalid RGB values. Please enter values between 0 and 255.\n");
                } else {
                    rgbToHex(r, g, b, hexColor);
                    printf("HEX Color Code: %s\n", hexColor);
                }
                break;

            case 2: // Convert HEX to RGB
                getHexFromUser(hexColor);
                if (!isValidHexColor(hexColor)) {
                    printf("Invalid HEX color code. Please use the format #RRGGBB.\n");
                } else {
                    hexToRgb(hexColor, &r, &g, &b);
                    printf("RGB Color Values: R=%d, G=%d, B=%d\n", r, g, b);
                }
                break;

            case 3: // Exit
                printf("Exiting the Color Code Converter. Goodbye!\n");
                exit(0);

            default:
                printf("Invalid choice! Please select a valid option.\n");
                break;
        }
    }

    return 0;
}