//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>

#define MAX_COLOR_NAME_LENGTH 20
#define MAX_HEXA_CODE_LENGTH 7

typedef struct {
    char name[MAX_COLOR_NAME_LENGTH];
    int r;
    int g;
    int b;
} Color;

// Function prototypes
void populateColors(Color *colors, int *count);
void convertToHex(Color color, char *hex);
void convertToColor(char *hex, Color *color);
void displayColors(const Color *colors, int count);
int isValidHex(const char *hex);

int main() {
    Color colors[256]; // Example size
    int colorCount = 0;
    char choice;
    
    // Populate initial color values
    populateColors(colors, &colorCount);
    
    while (1) {
        printf("\nColor Code Converter Menu:\n");
        printf("1. View Colors\n");
        printf("2. Convert RGB to HEX\n");
        printf("3. Convert HEX to RGB\n");
        printf("4. Exit\n");
        
        printf("Enter your choice (1-4): ");
        choice = getchar();
        while (getchar() != '\n'); // clear input buffer

        switch (choice) {
            case '1':
                displayColors(colors, colorCount);
                break;
            
            case '2': {
                Color color;
                printf("Enter color name (in lowercase): ");
                fgets(color.name, MAX_COLOR_NAME_LENGTH, stdin);
                color.name[strcspn(color.name, "\n")] = 0; // Remove newline

                // Find the color
                for (int i = 0; i < colorCount; i++) {
                    if (strcmp(colors[i].name, color.name) == 0) {
                        char hex[MAX_HEXA_CODE_LENGTH];
                        convertToHex(colors[i], hex);
                        printf("HEX Code for %s: %s\n", colors[i].name, hex);
                        break;
                    }
                }
                break;
            }
            
            case '3': {
                char hexInput[MAX_HEXA_CODE_LENGTH];
                printf("Enter HEX Code (without #): ");
                fgets(hexInput, MAX_HEXA_CODE_LENGTH, stdin);
                hexInput[strcspn(hexInput, "\n")] = 0; // Remove newline

                if (isValidHex(hexInput)) {
                    Color color;
                    convertToColor(hexInput, &color);
                    printf("RGB for #%s: (%d, %d, %d)\n", hexInput, color.r, color.g, color.b);
                } else {
                    printf("Invalid HEX Code.\n");
                }
                break;
            }
            
            case '4':
                printf("Exiting the program.\n");
                return 0;

            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}

void populateColors(Color *colors, int *count) {
    // Adding some pre-defined colors
    strcpy(colors[*count].name, "red");
    colors[*count].r = 255; colors[*count].g = 0; colors[*count].b = 0;
    (*count)++;

    strcpy(colors[*count].name, "green");
    colors[*count].r = 0; colors[*count].g = 255; colors[*count].b = 0;
    (*count)++;

    strcpy(colors[*count].name, "blue");
    colors[*count].r = 0; colors[*count].g = 0; colors[*count].b = 255;
    (*count)++;

    strcpy(colors[*count].name, "yellow");
    colors[*count].r = 255; colors[*count].g = 255; colors[*count].b = 0;
    (*count)++;

    strcpy(colors[*count].name, "cyan");
    colors[*count].r = 0; colors[*count].g = 255; colors[*count].b = 255;
    (*count)++;

    strcpy(colors[*count].name, "magenta");
    colors[*count].r = 255; colors[*count].g = 0; colors[*count].b = 255;
    (*count)++;
}

void convertToHex(Color color, char *hex) {
    sprintf(hex, "%02X%02X%02X", color.r, color.g, color.b);
}

void convertToColor(char *hex, Color *color) {
    unsigned int r, g, b;
    sscanf(hex, "%2X%2X%2X", &r, &g, &b);
    color->r = (int)r;
    color->g = (int)g;
    color->b = (int)b;
}

void displayColors(const Color *colors, int count) {
    printf("\nAvailable Colors:\n");
    for (int i = 0; i < count; i++) {
        printf("Name: %s, RGB: (%d, %d, %d)\n", 
                colors[i].name, colors[i].r, colors[i].g, colors[i].b);
    }
}

int isValidHex(const char *hex) {
    if (strlen(hex) != 6) {
        return 0; // HEX must be 6 characters long
    }
    for (int i = 0; i < 6; i++) {
        if (!isxdigit(hex[i])) {
            return 0; // Must be hex digits
        }
    }
    return 1;
}