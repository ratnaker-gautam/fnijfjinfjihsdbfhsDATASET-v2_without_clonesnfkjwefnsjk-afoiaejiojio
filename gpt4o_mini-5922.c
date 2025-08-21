//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: surprised
#include <stdio.h>
#include <stdlib.h>

#define MAX_COLORS 100

// Structure to hold RGB color values
typedef struct {
    int r; // Red
    int g; // Green
    int b; // Blue
} Color;

// Function prototypes
void displayColors(Color colors[], int count);
void convertColorToHex(Color color, char hex[]);
void convertHexToColor(const char hex[], Color *color);
void promptForColors(Color colors[], int *count);
void displayMenu();

int main() {
    Color colors[MAX_COLORS];
    int count = 0;

    printf("Welcome to the Color Code Converter!\n");
    printf("Unleash your creativity with colors that astonish!\n\n");

    while (1) {
        displayMenu();
        int choice;
        printf("Your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                promptForColors(colors, &count);
                break;
            case 2:
                displayColors(colors, count);
                break;
            case 3: {
                char hex[7];
                printf("Enter HEX color code (without '#'): ");
                scanf("%6s", hex);
                Color color;
                convertHexToColor(hex, &color);
                printf("Converted to RGB: (%d, %d, %d)\n", color.r, color.g, color.b);
                break;
            }
            case 4: {
                Color color;
                printf("Enter RGB values:\n");
                printf("R: ");
                scanf("%d", &color.r);
                printf("G: ");
                scanf("%d", &color.g);
                printf("B: ");
                scanf("%d", &color.b);
                char hex[7];
                convertColorToHex(color, hex);
                printf("Converted to HEX: #%s\n", hex);
                break;
            }
            case 5:
                printf("Exiting the program. Thanks for using the Color Code Converter!\n");
                exit(0);
            default:
                printf("Oops! That’s not a valid option. Please try again.\n");
                break;
        }
        printf("\n");
    }
}

// Function to display color choices
void displayMenu() {
    printf("Menu:\n");
    printf("1. Add new color\n");
    printf("2. Display current colors\n");
    printf("3. Convert HEX to RGB\n");
    printf("4. Convert RGB to HEX\n");
    printf("5. Exit\n");
}

// Function to input colors
void promptForColors(Color colors[], int *count) {
    if (*count >= MAX_COLORS) {
        printf("Wow! You've reached the maximum colors limit!\n");
        return;
    }

    printf("Enter RGB values for Color %d:\n", *count + 1);
    printf("R (0-255): ");
    scanf("%d", &colors[*count].r);
    printf("G (0-255): ");
    scanf("%d", &colors[*count].g);
    printf("B (0-255): ");
    scanf("%d", &colors[*count].b);

    // Validate input color values
    if (colors[*count].r < 0 || colors[*count].r > 255 ||
        colors[*count].g < 0 || colors[*count].g > 255 ||
        colors[*count].b < 0 || colors[*count].b > 255) {
        printf("Invalid color values entered! Please enter values between 0 and 255.\n");
        return;
    }

    (*count)++;
    printf("Color added successfully! Total colors: %d\n", *count);
}

// Function to display colors
void displayColors(Color colors[], int count) {
    if (count == 0) {
        printf("No colors to display! Please add some colors first.\n");
        return;
    }

    printf("Displaying all stored colors:\n");
    for (int i = 0; i < count; i++) {
        printf("Color %d: RGB(%d, %d, %d)\n", i + 1, colors[i].r, colors[i].g, colors[i].b);
    }
}

// Function to convert RGB to Hex
void convertColorToHex(Color color, char hex[]) {
    sprintf(hex, "%02X%02X%02X", color.r, color.g, color.b);
}

// Function to convert Hex to RGB
void convertHexToColor(const char hex[], Color *color) {
    sscanf(hex, "%2x%2x%2x", &color->r, &color->g, &color->b);
}