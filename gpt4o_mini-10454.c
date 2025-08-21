//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLORS 100

typedef struct {
    char colorName[50];
    int r;
    int g;
    int b;
} Color;

void initializeColor(Color* color, const char* name, int red, int green, int blue) {
    strncpy(color->colorName, name, sizeof(color->colorName) - 1);
    color->r = red;
    color->g = green;
    color->b = blue;
}

void printColor(Color color) {
    printf("Color Name: %s | RGB(%d, %d, %d)\n", color.colorName, color.r, color.g, color.b);
}

void convertHexToRGB(const char* hex, int* r, int* g, int* b) {
    if (strlen(hex) != 7 || hex[0] != '#') {
        fprintf(stderr, "Invalid HEX format. Please use #RRGGBB format.\n");
        exit(EXIT_FAILURE);
    }

    sscanf(hex + 1, "%02x%02x%02x", r, g, b);
}

void convertRGBToHex(int r, int g, int b, char* hex) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

void readColors(Color colors[], int* colorCount) {
    FILE* file = fopen("colors.txt", "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open colors.txt file. Please ensure the file exists.\n");
        exit(EXIT_FAILURE);
    }

    *colorCount = 0;
    while (fscanf(file, "%49s %d %d %d", colors[*colorCount].colorName, &colors[*colorCount].r, 
                  &colors[*colorCount].g, &colors[*colorCount].b) == 4) {
        (*colorCount)++;
    }
    fclose(file);
}

void findColorByName(Color colors[], int colorCount, const char* name) {
    for (int i = 0; i < colorCount; i++) {
        if (strcasecmp(colors[i].colorName, name) == 0) {
            printColor(colors[i]);
            return;
        }
    }
    printf("Color %s not found in the database.\n", name);
}

void displayMenu() {
    printf("\nColor Code Converter\n");
    printf("1. Convert HEX to RGB\n");
    printf("2. Convert RGB to HEX\n");
    printf("3. Find color by name\n");
    printf("4. Exit\n");
    printf("Select an option: ");
}

int main() {
    Color colors[MAX_COLORS];
    int colorCount = 0;
    char hex[8];
    int r, g, b;
    int option;
    char colorName[50];
    
    // Load colors from a file
    readColors(colors, &colorCount);
    
    while (1) {
        displayMenu();
        scanf("%d", &option);
        
        switch(option) {
            case 1:
                printf("Enter HEX color code (#RRGGBB): ");
                scanf("%s", hex);
                convertHexToRGB(hex, &r, &g, &b);
                printf("RGB: (%d, %d, %d)\n", r, g, b);
                break;
            case 2:
                printf("Enter RGB values (R G B): ");
                scanf("%d %d %d", &r, &g, &b);
                convertRGBToHex(r, g, b, hex);
                printf("HEX: %s\n", hex);
                break;
            case 3:
                printf("Enter color name: ");
                scanf("%s", colorName);
                findColorByName(colors, colorCount, colorName);
                break;
            case 4:
                printf("Exiting the program...\n");
                exit(EXIT_SUCCESS);
            default:
                printf("Invalid option! Please try again.\n");
        }
    }
    
    return 0;
}