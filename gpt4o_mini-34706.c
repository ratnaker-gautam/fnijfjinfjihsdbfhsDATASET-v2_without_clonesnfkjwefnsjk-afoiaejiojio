//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_COLOR_LENGTH 10
#define MAX_HEX_LENGTH 7
#define MAX_NAME_LENGTH 20

// Structure to hold color details
struct Rainbow {
    char name[MAX_NAME_LENGTH];
    unsigned char r, g, b;
};

// Function to convert decimal to hexadecimal
void decimalToHex(int d, char *hex) {
    sprintf(hex, "#%02X%02X%02X", d, d, d);
}

// Function to convert RGB to hexadecimal
void rgbToHex(unsigned char r, unsigned char g, unsigned char b, char *hex) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

// Function to display the surrealist palette
void displayPalette(struct Rainbow *colors, int count) {
    printf("\nWelcome to the Surrealist Color Palette:\n");
    for (int i = 0; i < count; i++) {
        char hex[MAX_HEX_LENGTH];
        rgbToHex(colors[i].r, colors[i].g, colors[i].b, hex);
        printf("Color Name: %s -> Hex: %s\n", colors[i].name, hex);
    }
}

// Magical function to generate a random rainbow
void generateRainbow(struct Rainbow *colors) {
    const char *colorNames[] = {
        "Whimsical Blue", "Galactic Green", "Mystical Moss",
        "Flamingo Pink", "Curious Coral", "Eclipsed Indigo",
        "Sunset Orange", "Dreamy Teal", "Lunar Lavender"
    };
    
    for (int i = 0; i < 9; i++) {
        strcpy(colors[i].name, colorNames[i]);
        colors[i].r = rand() % 256;
        colors[i].g = rand() % 256;
        colors[i].b = rand() % 256;
    }
}

int main() {
    srand(time(NULL)); // Initiate the seed of chaos
    
    struct Rainbow colors[9];
    generateRainbow(colors);
    
    // Display the surrealistic color palette
    displayPalette(colors, 9);
    
    char hex[MAX_HEX_LENGTH];
    
    // Surreal conversion from name to hex color
    printf("\nIncredible Color Conversion:\n");
    char inputColor[MAX_COLOR_LENGTH];
    
    while (1) {
        printf("Whisper a color name (or type 'exit' to dissolve): ");
        scanf("%s", inputColor);
        
        if (strcmp(inputColor, "exit") == 0) {
            printf("The colors fade... Goodnight!\n");
            break;
        }
        
        int found = 0;
        for (int i = 0; i < 9; i++) {
            if (strcasecmp(inputColor, colors[i].name) == 0) {
                rgbToHex(colors[i].r, colors[i].g, colors[i].b, hex);
                printf("The enchanted hex code for '%s': %s\n", colors[i].name, hex);
                found = 1;
                break;
            }
        }
        
        if (!found) {
            printf("The cosmos does not recognize this color. Perhaps it swims in another dimension?\n");
        }
    }
    
    return 0;
}