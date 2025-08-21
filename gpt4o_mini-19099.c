//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: realistic
#include <stdio.h>
#include <stdlib.h>

// Function to convert hex color code to RGB format
void hexToRGB(const char *hex, int *r, int *g, int *b) {
    if (hex[0] != '#' || (strlen(hex) != 7 && strlen(hex) != 4)) {
        printf("Invalid hex color string. Must start with '#' and be 7 or 4 chars.\n");
        exit(EXIT_FAILURE);
    }

    if (strlen(hex) == 7) {
        // Full 6 characters, parse normally
        sscanf(hex + 1, "%02x%02x%02x", r, g, b);
    } else if (strlen(hex) == 4) {
        // Short 3 characters, expand to 6
        *r = (hex[1] - '0') < 10 ? (hex[1] - '0') * 16 : (hex[1] - 'a' + 10) * 16;
        *g = (hex[2] - '0') < 10 ? (hex[2] - '0') * 16 : (hex[2] - 'a' + 10) * 16;
        *b = (hex[3] - '0') < 10 ? (hex[3] - '0') * 16 : (hex[3] - 'a' + 10) * 16;

        *r += *r; // Double the value for the 6 character representation
        *g += *g;
        *b += *b;
    }
}

// Function to convert RGB to hex color code
void rgbToHex(int r, int g, int b, char *hex) {
    sprintf(hex, "#%02x%02x%02x", r, g, b);
}

// Main function to test the color conversion
int main() {
    char hexColor[8]; // Store hex color string (7 + null terminator)
    int r, g, b;
    char convertedHex[8]; // Store converted hex color string

    printf("Welcome to Color Code Converter!\n");
    printf("Enter a hex color code (e.g., #ff5733 or #f53): ");
    scanf("%s", hexColor);

    // Convert hex to RGB
    hexToRGB(hexColor, &r, &g, &b);
    printf("RGB components: R: %d, G: %d, B: %d\n", r, g, b);

    // Convert back RGB to hex
    rgbToHex(r, g, b, convertedHex);
    printf("Converted back to hex: %s\n", convertedHex);

    // Ask the user if they want to convert more colors
    char more;
    do {
        printf("Do you want to convert another color? (y/n): ");
        scanf(" %c", &more);

        if (more == 'y' || more == 'Y') {
            printf("Enter a hex color code: ");
            scanf("%s", hexColor);
            hexToRGB(hexColor, &r, &g, &b);
            printf("RGB components: R: %d, G: %d, B: %d\n", r, g, b);
            rgbToHex(r, g, b, convertedHex);
            printf("Converted back to hex: %s\n", convertedHex);
        } else if (more != 'n' && more != 'N') {
            printf("Invalid input. Please enter 'y' or 'n'.\n");
        }
        
    } while (more == 'y' || more == 'Y');

    printf("Thank you for using Color Code Converter!\n");

    return 0;
}