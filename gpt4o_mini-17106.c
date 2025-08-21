//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COLORS 256
#define COLOR_CODE_MAX_LENGTH 10

// Structure to hold a color
typedef struct {
    char name[50];
    unsigned char red;
    unsigned char green;
    unsigned char blue;
} Color;

// In an apocalyptic world where colors are fading away, survivors jot down color codes 
// and their RGB values for aid in scavenging supplies and crafting.
Color colorPalette[MAX_COLORS];
int colorCount = 0;

// Function to load colors from a file, emulating a research library of color survival guides
void loadColors(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open color database");
        exit(EXIT_FAILURE);
    }
    
    while (fscanf(file, "%49s %hhu %hhu %hhu", colorPalette[colorCount].name,
                  &colorPalette[colorCount].red,
                  &colorPalette[colorCount].green,
                  &colorPalette[colorCount].blue) == 4) {
        colorCount++;
    }
    
    fclose(file);
}

// Converts RGB values to hex representation, a crucial skill in obtaining disguises from scrap materials
void rgbToHex(unsigned char red, unsigned char green, unsigned char blue, char *hex) {
    sprintf(hex, "#%02X%02X%02X", red, green, blue);
}

// Converts hex input to RGB values; can be used to decipher found markings on ruins
int hexToRgb(const char *hex, unsigned char *red, unsigned char *green, unsigned char *blue) {
    if (hex[0] != '#' || strlen(hex) != 7) {
        return -1; // Invalid format
    }
    sscanf(hex + 1, "%2hhX%2hhX%2hhX", red, green, blue);
    return 0; // Success
}

// Function to display the color palette, a heritage of survival
void displayPalette() {
    printf("\n--- Surviving Color Palette ---\n");
    for (int i = 0; i < colorCount; i++) {
        printf("Name: %-20s RGB: (%3u, %3u, %3u)\n", colorPalette[i].name, 
               colorPalette[i].red, colorPalette[i].green, colorPalette[i].blue);
    }
    printf("--------------------------------\n");
}

// Main function resembling the chaotic essence of surviving in a world full of fading colors
int main() {
    char colorName[50];
    char hex[COLOR_CODE_MAX_LENGTH];
    unsigned char red, green, blue;
    
    // Load available colors from "colors.txt" - a dusty scroll of knowledge found in the ruins
    loadColors("colors.txt");
    
    // Display the loaded color palette
    displayPalette();

    while (1) {
        printf("\nEnter a color name to get RGB values (or 'exit' to quit): ");
        scanf(" %49s", colorName);
        
        if (strcmp(colorName, "exit") == 0) {
            printf("Exiting the color conversion world. Stay safe!\n");
            break;
        }

        int found = 0;
        for (int i = 0; i < colorCount; i++) {
            if (strcasecmp(colorName, colorPalette[i].name) == 0) {
                found = 1;
                printf("RGB values for %s: (%u, %u, %u)\n", colorName,
                       colorPalette[i].red, colorPalette[i].green, colorPalette[i].blue);
                rgbToHex(colorPalette[i].red, colorPalette[i].green, colorPalette[i].blue, hex);
                printf("Hex code for %s: %s\n", colorName, hex);
                break;
            }
        }
        
        if (!found) {
            printf("Color name not found in resources. Perhaps it has faded from memory.\n");
            printf("Input an RGB value to convert to hex (format: R G B): ");
            int r, g, b;
            scanf("%d %d %d", &r, &g, &b);
            char hexOutput[COLOR_CODE_MAX_LENGTH];
            rgbToHex((unsigned char)r, (unsigned char)g, (unsigned char)b, hexOutput);
            printf("Hex representation: %s\n", hexOutput);
        }
    }
    
    return 0;
}