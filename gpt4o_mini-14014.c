//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void rgbToHex(int r, int g, int b, char *hex) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

void hexToRgb(const char *hex, int *r, int *g, int *b) {
    sscanf(hex + 1, "%02X%02X%02X", r, g, b);
}

void rgbInput() {
    int r, g, b;
    char hex[8];
    printf("Enter Red (0-255): ");
    scanf("%d", &r);
    printf("Enter Green (0-255): ");
    scanf("%d", &g);
    printf("Enter Blue (0-255): ");
    scanf("%d", &b);
    
    if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
        printf("Error: RGB values must be between 0 and 255.\n");
        return;
    }
    
    rgbToHex(r, g, b, hex);
    printf("HEX color code: %s\n", hex);
}

void hexInput() {
    char hex[8];
    int r, g, b;
    printf("Enter HEX color code (e.g., #FF5733): ");
    scanf("%s", hex);
    
    if (hex[0] != '#' || strlen(hex) != 7) {
        printf("Error: Invalid HEX color code format. Use #RRGGBB.\n");
        return;
    }
    
    hexToRgb(hex, &r, &g, &b);
    printf("RGB values: R: %d, G: %d, B: %d\n", r, g, b);
}

int main() {
    int choice;
    
    while (1) {
        printf("\n--- Color Code Converter ---\n");
        printf("1. RGB to HEX\n");
        printf("2. HEX to RGB\n");
        printf("3. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                rgbInput();
                break;
            case 2:
                hexInput();
                break;
            case 3:
                printf("Exiting the program. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    
    return 0;
}