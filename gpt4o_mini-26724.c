//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function Prototypes
void rgbToHex(int r, int g, int b, char* hexColor);
void hexToRgb(const char* hexColor, int* r, int* g, int* b);
int isValidHex(const char* hexColor);
void displayMenu();
void processChoice(int choice);

int main() {
    int choice;

    while (1) {
        displayMenu();
        printf("Enter your choice (1 - 3, 0 to exit): ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number.\n");
            while(getchar() != '\n'); // Clear the input buffer
            continue;
        }

        if (choice == 0) {
            printf("Exiting the program...\n");
            break;
        }

        processChoice(choice);
    }

    return 0;
}

void displayMenu() {
    printf("\nColor Code Converter Menu:\n");
    printf("1. Convert RGB to HEX\n");
    printf("2. Convert HEX to RGB\n");
    printf("3. Exit\n");
}

void processChoice(int choice) {
    switch (choice) {
        case 1: {
            int r, g, b;
            char hexColor[8];

            printf("Enter Red (0-255): ");
            if (scanf("%d", &r) != 1 || r < 0 || r > 255) {
                printf("Invalid input for Red!\n");
                return;
            }
            printf("Enter Green (0-255): ");
            if (scanf("%d", &g) != 1 || g < 0 || g > 255) {
                printf("Invalid input for Green!\n");
                return;
            }
            printf("Enter Blue (0-255): ");
            if (scanf("%d", &b) != 1 || b < 0 || b > 255) {
                printf("Invalid input for Blue!\n");
                return;
            }

            rgbToHex(r, g, b, hexColor);
            printf("HEX Color: %s\n", hexColor);
            break;
        }
        case 2: {
            char hexColor[8];
            int r, g, b;

            printf("Enter HEX Color (Format: #RRGGBB): ");
            scanf("%s", hexColor);
            if (!isValidHex(hexColor)) {
                printf("Invalid HEX format!\n");
                return;
            }

            hexToRgb(hexColor, &r, &g, &b);
            printf("RGB Color: (%d, %d, %d)\n", r, g, b);
            break;
        }
        case 3:
            printf("Exiting...\n");
            break;
        default:
            printf("Invalid option! Please choose again.\n");
    }
}

void rgbToHex(int r, int g, int b, char* hexColor) {
    sprintf(hexColor, "#%02X%02X%02X", r, g, b);
}

void hexToRgb(const char* hexColor, int* r, int* g, int* b) {
    sscanf(hexColor + 1, "%02X%02X%02X", r, g, b);
}

int isValidHex(const char* hexColor) {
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