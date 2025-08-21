//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: peaceful
#include <stdio.h>

// Function prototypes
void rgbToHex(int r, int g, int b, char *hex);
void hexToRgb(const char *hex, int *r, int *g, int *b);
void displayMenu();
void executeColorConversion();

int main() {
    printf("Welcome to the Color Code Converter!\n");
    printf("In this serene space, you will find peace through color conversion.\n");
    
    while (1) {
        executeColorConversion();
        
        char choice;
        printf("\nWould you like to perform another conversion? (y/n): ");
        scanf(" %c", &choice);
        
        if (choice != 'y') {
            printf("Thank you for using the Color Code Converter. Have a colorful day!\n");
            break;
        }
    }
    
    return 0;
}

void executeColorConversion() {
    int choice;

    displayMenu();
    printf("Please enter your choice: ");
    scanf("%d", &choice);

    switch (choice) {
        case 1: {
            int r, g, b;
            char hex[8]; // #RRGGBB + null terminator
            printf("Enter the Red component (0-255): ");
            scanf("%d", &r);
            printf("Enter the Green component (0-255): ");
            scanf("%d", &g);
            printf("Enter the Blue component (0-255): ");
            scanf("%d", &b);

            if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
                printf("Error: Invalid RGB values. Please enter values between 0 and 255.\n");
                return;
            }

            rgbToHex(r, g, b, hex);
            printf("Hexadecimal color code: %s\n", hex);
            break;
        }
        
        case 2: {
            char hex[8];
            int r, g, b;
            printf("Enter the Hexadecimal color code (e.g., #FF5733): ");
            scanf("%s", hex);

            hexToRgb(hex, &r, &g, &b);
            printf("RGB color code: (%d, %d, %d)\n", r, g, b);
            break;
        }
        
        case 3: {
            printf("Exiting the color converter. Wishing you peace and color harmony!\n");
            break;
        }
        
        default:
            printf("Error: Invalid choice! Please select 1, 2, or 3.\n");
            break;
    }
}

void rgbToHex(int r, int g, int b, char *hex) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

void hexToRgb(const char *hex, int *r, int *g, int *b) {
    if (sscanf(hex + 1, "%02X%02X%02X", r, g, b) != 3) {
        printf("Error: Invalid Hexadecimal format. Please use #RRGGBB format.\n");
    }
}

void displayMenu() {
    printf("\nColor Conversion Menu:\n");
    printf("1. Convert RGB to Hexadecimal\n");
    printf("2. Convert Hexadecimal to RGB\n");
    printf("3. Exit\n");
}