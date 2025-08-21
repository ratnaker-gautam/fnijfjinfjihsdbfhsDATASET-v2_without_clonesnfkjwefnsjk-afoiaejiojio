//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>

void rgbToHex(int r, int g, int b, char* hex) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

void hexToRgb(const char* hex, int* r, int* g, int* b) {
    sscanf(hex + 1, "%02X%02X%02X", r, g, b);
}

void displayMenu() {
    printf("===================================\n");
    printf("      C Color Code Converter       \n");
    printf("===================================\n");
    printf("1. Convert RGB to Hex\n");
    printf("2. Convert Hex to RGB\n");
    printf("3. Exit\n");
    printf("===================================\n");
    printf("Select an option (1-3): ");
}

int main() {
    int choice;
    
    do {
        displayMenu();
        scanf("%d", &choice);
        
        switch (choice) {
            case 1: {
                int r, g, b;
                char hex[8]; // Hex string will be like #RRGGBB
                printf("Enter RGB values (0-255) separated by space (R G B): ");
                scanf("%d %d %d", &r, &g, &b);
                
                if (r < 0 || g < 0 || b < 0 || r > 255 || g > 255 || b > 255) {
                    printf("Error: Please enter valid RGB values between 0 and 255.\n");
                    break;
                }
                
                rgbToHex(r, g, b, hex);
                printf("Hex Value: %s\n", hex);
                break;
            }
            case 2: {
                char hex[8];
                int r, g, b;
                printf("Enter Hex value (e.g. #FF5733): ");
                scanf("%s", hex);
                
                if (hex[0] != '#' || strlen(hex) != 7) {
                    printf("Error: Please enter a valid hex code (e.g. #RRGGBB).\n");
                    break;
                }
                
                hexToRgb(hex, &r, &g, &b);
                printf("RGB Value: %d, %d, %d\n", r, g, b);
                break;
            }
            case 3:
                printf("Exiting the program. Goodbye!\n");
                break;
            default:
                printf("Error: Invalid choice, please select a valid option.\n");
        }
        
        printf("\n");
    } while (choice != 3);
    
    return 0;
}