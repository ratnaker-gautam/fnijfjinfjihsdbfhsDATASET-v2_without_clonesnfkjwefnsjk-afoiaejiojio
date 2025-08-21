//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert RGB to Hex
void rgbToHex(int r, int g, int b, char *hex) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

// Function to convert Hex to RGB
void hexToRgb(const char *hex, int *r, int *g, int *b) {
    if (sscanf(hex, "#%02X%02X%02X", r, g, b) != 3) {
        fprintf(stderr, "Invalid hex color format.\n");
        exit(EXIT_FAILURE);
    }
}

// Function to display the menu
void displayMenu() {
    printf("Color Code Converter\n");
    printf("1. Convert RGB to Hex\n");
    printf("2. Convert Hex to RGB\n");
    printf("3. Exit\n");
    printf("Choose an option: ");
}

// Main function
int main() {
    int choice;
    do {
        displayMenu();
        scanf("%d", &choice);
        
        switch (choice) {
            case 1: {
                int r, g, b;
                char hex[7];
                
                printf("Enter RGB values (0-255, space-separated): ");
                scanf("%d %d %d", &r, &g, &b);
                
                if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
                    fprintf(stderr, "RGB values must be in the range 0-255.\n");
                    continue;
                }
                
                rgbToHex(r, g, b, hex);
                printf("Hex color code: %s\n", hex);
                break;
            }
            case 2: {
                char hex[7];
                int r, g, b;

                printf("Enter hex color code (e.g., #FF5733): ");
                scanf("%s", hex);
                
                hexToRgb(hex, &r, &g, &b);
                printf("RGB values: (%d, %d, %d)\n", r, g, b);
                break;
            }
            case 3:
                printf("Exiting the program.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    } while (choice != 3);
    
    return 0;
}