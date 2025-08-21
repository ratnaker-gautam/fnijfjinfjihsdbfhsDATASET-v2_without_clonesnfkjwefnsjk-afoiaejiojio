//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLOR_NAME_LENGTH 50
#define MAX_HEX_LENGTH 7

typedef struct Color {
    char name[MAX_COLOR_NAME_LENGTH];
    char hex[MAX_HEX_LENGTH];
} Color;

Color colorPalette[] = {
    {"Red", "#FF0000"},
    {"Green", "#00FF00"},
    {"Blue", "#0000FF"},
    {"White", "#FFFFFF"},
    {"Black", "#000000"},
    {"Yellow", "#FFFF00"},
    {"Magenta", "#FF00FF"},
    {"Cyan", "#00FFFF"},
    {"Gray", "#808080"},
    {"Orange", "#FFA500"},
    {"Purple", "#800080"},
    {"Pink", "#FFC0CB"}
};

int numColors = sizeof(colorPalette) / sizeof(colorPalette[0]);

void convertHexToRGB(const char *hex, int *r, int *g, int *b) {
    if (hex[0] == '#') {
        sscanf(hex + 1, "%2x%2x%2x", r, g, b);
    } else {
        fprintf(stderr, "Invalid hex format\n");
    }
}

void convertRGBToHex(int r, int g, int b, char *hex) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

void displayColorPalette() {
    printf("Available colors:\n");
    for (int i = 0; i < numColors; i++) {
        printf("%s: %s\n", colorPalette[i].name, colorPalette[i].hex);
    }
}

void findColorByName(const char *colorName) {
    for (int i = 0; i < numColors; i++) {
        if (strcasecmp(colorPalette[i].name, colorName) == 0) {
            printf("Hex code for %s is: %s\n", colorName, colorPalette[i].hex);
            return;
        }
    }
    printf("Color %s not found in the palette.\n", colorName);
}

void findColorByHex(const char *hex) {
    int r, g, b;
    convertHexToRGB(hex, &r, &g, &b);
    char hexResult[MAX_HEX_LENGTH];
    convertRGBToHex(r, g, b, hexResult);
    
    for (int i = 0; i < numColors; i++) {
        if (strcmp(colorPalette[i].hex, hexResult) == 0) {
            printf("Color with hex code %s is: %s\n", hex, colorPalette[i].name);
            return;
        }
    }
    printf("No color found for hex code %s.\n", hex);
}

int main() {
    char userInput[MAX_COLOR_NAME_LENGTH];
    char hexInput[MAX_HEX_LENGTH];

    printf("Welcome to the Color Code Converter!\n");
    
    while (1) {
        printf("\nChoose an option:\n");
        printf("1. Find color by name\n");
        printf("2. Find color by hex code\n");
        printf("3. Display color palette\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        
        int choice;
        scanf("%d", &choice);
        getchar(); // consume newline

        switch (choice) {
            case 1:
                printf("Enter color name: ");
                fgets(userInput, MAX_COLOR_NAME_LENGTH, stdin);
                userInput[strcspn(userInput, "\n")] = 0; // strip newline
                findColorByName(userInput);
                break;

            case 2:
                printf("Enter hex code (e.g., #FF5733): ");
                fgets(hexInput, MAX_HEX_LENGTH, stdin);
                hexInput[strcspn(hexInput, "\n")] = 0; // strip newline
                findColorByHex(hexInput);
                break;

            case 3:
                displayColorPalette();
                break;

            case 4:
                printf("Exiting the Color Code Converter. Thank you!\n");
                exit(0);

            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}