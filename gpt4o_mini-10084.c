//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLOR_NAME 30
#define MAX_RGB 256

typedef struct {
    char name[MAX_COLOR_NAME];
    unsigned char r;
    unsigned char g;
    unsigned char b;
} Color;

// Function prototypes
void convertHexToRGB(const char* hex, unsigned char* r, unsigned char* g, unsigned char* b);
void convertRGBToHex(unsigned char r, unsigned char g, unsigned char b, char* hex);
void printColor(const Color* color);
void loadColorData(Color* colors, int* count);
void displayMenu();
void handleConversion(Color* colors, int count);
void handleAddColor(Color* colors, int* count);
void handleListColors(const Color* colors, int count);

int main() {
    Color colors[100];
    int count = 0;

    loadColorData(colors, &count);

    while (1) {
        displayMenu();
        int option;
        scanf("%d", &option);

        switch (option) {
            case 1:
                handleConversion(colors, count);
                break;
            case 2:
                handleAddColor(colors, &count);
                break;
            case 3:
                handleListColors(colors, count);
                break;
            case 0:
                printf("Exiting the program. Goodbye!\n");
                exit(0);
                break;
            default:
                printf("Invalid option, please try again.\n");
                break;
        }
    }

    return 0;
}

void loadColorData(Color* colors, int* count) {
    // Sample color data
    const char* colorData[][4] = {
        {"Red", "255", "0", "0"},
        {"Green", "0", "255", "0"},
        {"Blue", "0", "0", "255"},
        {"Black", "0", "0", "0"},
        {"White", "255", "255", "255"},
        {"Yellow", "255", "255", "0"},
        {"Cyan", "0", "255", "255"},
        {"Magenta", "255", "0", "255"}
    };

    for (int i = 0; i < sizeof(colorData) / sizeof(colorData[0]); i++) {
        strcpy(colors[*count].name, colorData[i][0]);
        colors[*count].r = (unsigned char) atoi(colorData[i][1]);
        colors[*count].g = (unsigned char) atoi(colorData[i][2]);
        colors[*count].b = (unsigned char) atoi(colorData[i][3]);
        (*count)++;
    }
}

void displayMenu() {
    printf("\nColor Code Converter Menu:\n");
    printf("1. Convert Hex Code to RGB\n");
    printf("2. Add a Custom Color\n");
    printf("3. List Available Colors\n");
    printf("0. Exit\n");
    printf("Please select an option: ");
}

void handleConversion(Color* colors, int count) {
    char hex[8];
    unsigned char r, g, b;

    printf("Enter a hex color code (e.g., #AABBCC): ");
    scanf("%s", hex);
    convertHexToRGB(hex, &r, &g, &b);
    printf("RGB Value: (%d, %d, %d)\n", r, g, b);
}

void convertHexToRGB(const char* hex, unsigned char* r, unsigned char* g, unsigned char* b) {
    if (hex[0] == '#') {
        sscanf(hex + 1, "%2hhx%2hhx%2hhx", r, g, b);
    }
}

void handleAddColor(Color* colors, int* count) {
    if (*count >= 100) {
        printf("Cannot add more colors, maximum limit reached.\n");
        return;
    }

    Color newColor;
    printf("Enter color name: ");
    scanf("%s", newColor.name);
    printf("Enter RGB values (0-255) separated by spaces: ");
    scanf("%hhu %hhu %hhu", &newColor.r, &newColor.g, &newColor.b);
    
    colors[*count] = newColor;
    (*count)++;
    printf("Color %s added successfully!\n", newColor.name);
}

void handleListColors(const Color* colors, int count) {
    printf("\nAvailable Colors:\n");
    for (int i = 0; i < count; i++) {
        printColor(&colors[i]);
    }
}

void printColor(const Color* color) {
    printf("Name: %-15s RGB: (%d, %d, %d)\n", color->name, color->r, color->g, color->b);
}