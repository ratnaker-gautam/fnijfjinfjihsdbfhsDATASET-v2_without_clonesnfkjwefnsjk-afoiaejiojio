//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 50

// Function prototypes
void hexToRgb(const char *hex, int *r, int *g, int *b);
void rgbToHex(int r, int g, int b, char *hex);
void displayMenu();
void clearInputBuffer();

int main() {
    int choice;
    char hex[MAX_INPUT_SIZE];
    int r, g, b;
    char rgbHex[8]; // #RRGGBB format

    while (1) {
        displayMenu();
        printf("Please enter your choice: ");
        scanf("%d", &choice);
        clearInputBuffer();

        if (choice == 1) {
            printf("Enter hex color code (e.g., #RRGGBB): ");
            fgets(hex, sizeof(hex), stdin);
            hex[strcspn(hex, "\n")] = 0; // Remove the newline character
            
            hexToRgb(hex, &r, &g, &b);
            printf("RGB Color: (%d, %d, %d)\n", r, g, b);
        } else if (choice == 2) {
            printf("Enter RGB values (R G B): ");
            scanf("%d %d %d", &r, &g, &b);
            clearInputBuffer();

            rgbToHex(r, g, b, rgbHex);
            printf("Hex Color Code: %s\n", rgbHex);
        } else if (choice == 3) {
            printf("Exiting the Color Code Converter...\n");
            break;
        } else {
            printf("Invalid choice! Please try again.\n");
        }
    }
    
    return 0;
}

void hexToRgb(const char *hex, int *r, int *g, int *b) {
    // Check for valid hex format 
    if (hex[0] == '#' && strlen(hex) == 7) {
        sscanf(hex + 1, "%02x%02x%02x", r, g, b);
    } else {
        printf("Invalid hex format! Please use #RRGGBB format.\n");
    }
}

void rgbToHex(int r, int g, int b, char *hex) {
    // Check for valid RGB values
    if ((r >= 0 && r <= 255) && (g >= 0 && g <= 255) && (b >= 0 && b <= 255)) {
        sprintf(hex, "#%02X%02X%02X", r, g, b);
    } else {
        printf("RGB values must be in the range of 0-255.\n");
        strcpy(hex, "#000000"); // Default value in case of error
    }
}

void displayMenu() {
    printf("\n");
    printf("=== Color Code Converter ===\n");
    printf("1. Convert Hex to RGB\n");
    printf("2. Convert RGB to Hex\n");
    printf("3. Exit\n");
    printf("============================\n");
}

void clearInputBuffer() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}