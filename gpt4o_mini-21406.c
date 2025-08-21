//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void hexToRGB(const char *hex, int *r, int *g, int *b) {
    if (hex[0] == '#') {
        hex++;
    }
    sscanf(hex, "%02x%02x%02x", r, g, b);
}

void rgbToHex(int r, int g, int b, char *hex) {
    sprintf(hex, "#%02x%02x%02x", r, g, b);
}

void displayMenu() {
    printf("\n🌈 Welcome to the Exciting C Color Code Converter! 🌈\n");
    printf("--------------------------------------------------\n");
    printf("1. Convert Hexadecimal to RGB\n");
    printf("2. Convert RGB to Hexadecimal\n");
    printf("3. Exit\n");
    printf("Please choose an option (1-3): ");
}

int main() {
    int choice, r, g, b;
    char hex[8];

    do {
        displayMenu();
        scanf("%d", &choice);
        printf("\n");

        switch (choice) {
            case 1:
                printf("Enter the Hex Color Code (e.g., #FF5733): ");
                scanf("%s", hex);
                
                // Removing # if present
                if (hex[0] == '#') {
                    hex[0] = ' ';
                }
                
                hexToRGB(hex, &r, &g, &b);
                printf("🎨 RGB Value: (%d, %d, %d)\n", r, g, b);
                break;

            case 2:
                printf("Enter RGB Values (0-255) separated by spaces: ");
                scanf("%d %d %d", &r, &g, &b);
                
                if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
                    printf("🚫 Invalid RGB values! Please ensure values are in range (0-255).\n");
                    break;
                }
                
                rgbToHex(r, g, b, hex);
                printf("🌈 Hexadecimal Color Code: %s\n", hex);
                break;

            case 3:
                printf("Thank you for using the C Color Code Converter! 🎉\n");
                break;

            default:
                printf("❌ Invalid choice! Please select a valid option (1-3).\n");
                break;
        }

    } while (choice != 3);

    return 0;
}