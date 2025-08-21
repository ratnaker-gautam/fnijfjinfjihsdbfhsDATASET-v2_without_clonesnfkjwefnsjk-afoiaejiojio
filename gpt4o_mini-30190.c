//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HEX_MAX_LENGTH 7 // #RRGGBB has a maximum length of 7
#define RGB_MAX_LENGTH 20 // "R, G, B" format can go up to 20 characters
#define MAX_COLOR_COUNT 100 // Maximum number of colors that can be stored

typedef struct {
    int r, g, b;
} Color;

Color hexToRGB(const char *hex) {
    Color color;
    
    if (hex[0] == '#') {
        hex++; // Skip the '#' character
    }
    
    sscanf(hex, "%02x%02x%02x", &color.r, &color.g, &color.b);
    
    return color;
}

void rgbToHex(const Color color, char *hex) {
    sprintf(hex, "#%02x%02x%02x", color.r, color.g, color.b);
}

void printColor(const Color color) {
    printf("RGB: (%d, %d, %d)\n", color.r, color.g, color.b);
}

void convertColors(char colors[MAX_COLOR_COUNT][HEX_MAX_LENGTH], int numColors) {
    char hex[HEX_MAX_LENGTH];
    
    for (int i = 0; i < numColors; i++) {
        Color rgbColor = hexToRGB(colors[i]);
        printf("Hex Color: %s -> ", colors[i]);
        printColor(rgbColor);
        
        rgbToHex(rgbColor, hex);
        printf("Converted back to Hex: %s\n", hex);
    }
}

int main() {
    char colors[MAX_COLOR_COUNT][HEX_MAX_LENGTH];
    int numColors = 0;
    
    printf("Welcome to the Color Code Converter!\n");
    printf("Enter color hex codes (e.g., #ff5733) or type 'exit' to finish:\n");
    
    while (numColors < MAX_COLOR_COUNT) {
        printf("Enter hex color %d: ", numColors + 1);
        fgets(colors[numColors], HEX_MAX_LENGTH, stdin);
        
        // Remove newline character if it exists
        colors[numColors][strcspn(colors[numColors], "\n")] = 0;
        
        if (strcmp(colors[numColors], "exit") == 0) {
            break; // Exit the loop
        }

        if (colors[numColors][0] == '#' && 
            strlen(colors[numColors]) == 7) {
            numColors++;
        } else {
            printf("Invalid hex code. Please enter a valid color code starting with '#'.\n");
        }
    }

    printf("\nYou entered %d valid colors:\n", numColors);
    convertColors(colors, numColors);
    
    return 0;
}