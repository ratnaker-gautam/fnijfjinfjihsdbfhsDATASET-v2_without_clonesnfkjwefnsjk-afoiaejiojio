//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

#define MAX_COLOR 255

// Function Prototypes
void displayMenu();
void rgbToHex(int r, int g, int b);
void hexToRgb(const char* hex);
void getInputRGB(int* r, int* g, int* b);
void getInputHex(char* hex);

int main() {
    int choice;

    do {
        displayMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                int r, g, b;
                getInputRGB(&r, &g, &b);
                rgbToHex(r, g, b);
                break;
            }
            case 2: {
                char hex[7];
                getInputHex(hex);
                hexToRgb(hex);
                break;
            }
            case 3:
                printf("Exiting the program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please select again.\n");
        }
    } while (choice != 3);

    return 0;
}

void displayMenu() {
    printf("\n--- Color Code Converter ---\n");
    printf("1. Convert RGB to Hex\n");
    printf("2. Convert Hex to RGB\n");
    printf("3. Exit\n");
    printf("Select an option: ");
}

void rgbToHex(int r, int g, int b) {
    if (r < 0 || r > MAX_COLOR || g < 0 || g > MAX_COLOR || b < 0 || b > MAX_COLOR) {
        printf("RGB values must be between 0 and %d.\n", MAX_COLOR);
        return;
    }
    printf("Hexadecimal Color Code: #%02X%02X%02X\n", r, g, b);
}

void hexToRgb(const char* hex) {
    int r, g, b;

    if (sscanf(hex, "#%02X%02X%02X", &r, &g, &b) == 3) {
        printf("RGB Color Code: (%d, %d, %d)\n", r, g, b);
    } else {
        printf("Invalid Hex Color Code. Please use format #RRGGBB.\n");
    }
}

void getInputRGB(int* r, int* g, int* b) {
    printf("Enter the red component (0-255): ");
    scanf("%d", r);
    printf("Enter the green component (0-255): ");
    scanf("%d", g);
    printf("Enter the blue component (0-255): ");
    scanf("%d", b);
}

void getInputHex(char* hex) {
    printf("Enter the hexadecimal color code (e.g., #FFFFFF): ");
    scanf("%6s", hex);  // Limit input to 6 characters.
}