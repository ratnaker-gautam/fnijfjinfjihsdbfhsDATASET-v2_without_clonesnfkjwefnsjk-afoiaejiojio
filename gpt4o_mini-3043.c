//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLOR_NAME_LENGTH 20
#define MAX_HEX_LENGTH 7

// Function declarations
void displayMenu();
void rgbToHex(int r, int g, int b, char* hexColor);
void hexToRgb(const char* hexColor, int* r, int* g, int* b);
void colorNameToRgb(const char* colorName, int* r, int* g, int* b);
void displayRgb(int r, int g, int b);
void displayHex(const char* hexColor);
void convertColor();

const char* colorNames[][2] = {
    {"red", "255,0,0"},
    {"green", "0,255,0"},
    {"blue", "0,0,255"},
    {"white", "255,255,255"},
    {"black", "0,0,0"},
    {"yellow", "255,255,0"},
    {"cyan", "0,255,255"},
    {"magenta", "255,0,255"},
    {"gray", "128,128,128"},
    {"purple", "128,0,128"},
    {NULL, NULL}
};

int main() {
    printf("Welcome to the Color Code Converter!\n");
    printf("Choose an option from the menu below:\n");
    
    int choice;
    do {
        displayMenu();
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                convertColor();
                break;
            case 2:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    } while (choice != 2);
    
    return 0;
}

void displayMenu() {
    printf("\nMenu:\n");
    printf("1. Convert Color\n");
    printf("2. Exit\n");
    printf("Enter your choice: ");
}

void rgbToHex(int r, int g, int b, char* hexColor) {
    snprintf(hexColor, MAX_HEX_LENGTH, "#%02X%02X%02X", r, g, b);
}

void hexToRgb(const char* hexColor, int* r, int* g, int* b) {
    sscanf(hexColor + 1, "%02X%02X%02X", r, g, b);
}

void colorNameToRgb(const char* colorName, int* r, int* g, int* b) {
    for (int i = 0; colorNames[i][0] != NULL; i++) {
        if (strcasecmp(colorName, colorNames[i][0]) == 0) {
            sscanf(colorNames[i][1], "%d,%d,%d", r, g, b);
            return;
        }
    }
    *r = *g = *b = -1; // Invalid color name
}

void displayRgb(int r, int g, int b) {
    if (r == -1) {
        printf("Invalid color name.\n");
    } else {
        printf("RGB: %d, %d, %d\n", r, g, b);
    }
}

void displayHex(const char* hexColor) {
    printf("Hex: %s\n", hexColor);
}

void convertColor() {
    printf("Color Conversion Options:\n");
    printf("1. RGB to Hex\n");
    printf("2. Hex to RGB\n");
    printf("3. Color Name to RGB\n");
    printf("4. Quit\n");
    printf("Choose an option: ");
    
    int option;
    scanf("%d", &option);
    
    if (option == 1) {
        int r, g, b;
        char hexColor[MAX_HEX_LENGTH];
        
        printf("Enter RGB values (r g b): ");
        scanf("%d %d %d", &r, &g, &b);
        
        rgbToHex(r, g, b, hexColor);
        displayHex(hexColor);
    } else if (option == 2) {
        char hexColor[MAX_HEX_LENGTH];
        int r, g, b;
        
        printf("Enter HEX value (e.g., #RRGGBB): ");
        scanf("%s", hexColor);
        
        hexToRgb(hexColor, &r, &g, &b);
        displayRgb(r, g, b);
    } else if (option == 3) {
        char colorName[MAX_COLOR_NAME_LENGTH];
        int r, g, b;
        
        printf("Enter color name: ");
        scanf("%s", colorName);
        
        colorNameToRgb(colorName, &r, &g, &b);
        displayRgb(r, g, b);
    } else if (option == 4) {
        printf("Exiting color conversion.\n");
    } else {
        printf("Invalid option.\n");
    }
}