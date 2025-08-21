//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert HEX color code to RGB
void hexToRGB(const char *hex, int *r, int *g, int *b) {
    // Check if the string starts with '#' and is 7 characters long
    if (hex[0] != '#' || strlen(hex) != 7) {
        printf("Invalid HEX color format!\n");
        exit(EXIT_FAILURE);
    }
    
    // Convert the HEX string to RGB values
    sscanf(hex + 1, "%02x%02x%02x", r, g, b);
}

// Function to convert RGB to HEX color code
void rgbToHex(int r, int g, int b, char *hex) {
    // Format RGB values to HEX string
    sprintf(hex, "#%02x%02x%02x", r, g, b);
}

// Function to display the color in various formats
void displayColor(const char *hex, int r, int g, int b) {
    printf("Color Representation:\n");
    printf("HEX: %s\n", hex);
    printf("RGB: (%d, %d, %d)\n", r, g, b);
}

int main() {
    char hexColor[8]; // HEX color code string
    int r, g, b;      // RGB values

    // User input for HEX color code
    printf("Enter a HEX color code (e.g., #ff5733): ");
    scanf("%7s", hexColor);

    // Convert HEX to RGB
    hexToRGB(hexColor, &r, &g, &b);
    displayColor(hexColor, r, g, b);

    // Convert back to HEX and display
    char hexFromRGB[8];
    rgbToHex(r, g, b, hexFromRGB);
    printf("Converted back to HEX: %s\n", hexFromRGB);

    // Color brightness calculation
    float brightness = (0.299 * r + 0.587 * g + 0.114 * b);
    printf("Color Brightness: %.2f\n", brightness);
    
    // Determine if the color is "light" or "dark"
    if (brightness > 127.5) {
        printf("The color is classified as LIGHT.\n");
    } else {
        printf("The color is classified as DARK.\n");
    }

    // Interactive option for color conversion
    char choice;
    printf("Do you want to convert RGB to HEX? (y/n): ");
    scanf(" %c", &choice);

    if (choice == 'y' || choice == 'Y') {
        int rInput, gInput, bInput;
        printf("Enter RGB values (r g b): ");
        scanf("%d %d %d", &rInput, &gInput, &bInput);

        // Validate input RGB values
        if (rInput < 0 || rInput > 255 || gInput < 0 || gInput > 255 || bInput < 0 || bInput > 255) {
            printf("Invalid RGB values! Please enter values between 0 and 255.\n");
            return EXIT_FAILURE;
        }

        // Convert RGB to HEX
        rgbToHex(rInput, gInput, bInput, hexFromRGB);
        printf("HEX representation of RGB(%d, %d, %d): %s\n", rInput, gInput, bInput, hexFromRGB);
    } else {
        printf("Exiting the program. Thank you for using the color converter!\n");
    }

    return EXIT_SUCCESS;
}