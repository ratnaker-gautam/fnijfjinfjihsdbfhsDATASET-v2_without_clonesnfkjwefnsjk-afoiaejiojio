//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

// Declare a structure to hold the color codes of the realm
typedef struct {
    int red;
    int green;
    int blue;
} Color;

// Function to display the color codes in a grand fashion
void displayColor(Color color) {
    printf("Hark! The Color of the Realm:\n");
    printf("  Red: %d\n", color.red);
    printf("  Green: %d\n", color.green);
    printf("  Blue: %d\n", color.blue);
}

// Function to convert from Hexadecimal to RGB format
Color hexToRGB(const char *hex) {
    Color color;
    // Validate the length of the hex string
    if (hex[0] == '#' && (strlen(hex) == 7 || strlen(hex) == 4)) {
        if (strlen(hex) == 7) {
            // Convert full hexadecimal string (like #RRGGBB)
            sscanf(hex, "#%02x%02x%02x", &color.red, &color.green, &color.blue);
        } else {
            // Convert shortened hexadecimal string (like #RGB)
            color.red = ((hex[1] >= 'a' ? hex[1] - 'a' + 10 : hex[1] - '0') * 16);
            color.red += (hex[1] >= 'a' ? hex[1] - 'a' + 10 : hex[1] - '0');
            color.green = ((hex[2] >= 'a' ? hex[2] - 'a' + 10 : hex[2] - '0') * 16);
            color.green += (hex[2] >= 'a' ? hex[2] - 'a' + 10 : hex[2] - '0');
            color.blue = ((hex[3] >= 'a' ? hex[3] - 'a' + 10 : hex[3] - '0') * 16);
            color.blue += (hex[3] >= 'a' ? hex[3] - 'a' + 10 : hex[3] - '0');
        }
    } else {
        // Assign colors to black if the input is invalid
        color.red = color.green = color.blue = 0;
        printf("Verily, the hex string dost not match the ancient format!\n");
    }
    return color;
}

// Function to ask the user for their hex color choice
void askForColor(char *hexColor) {
    printf("Good traveler! Pray, enter thy color in Hexadecimal format (e.g., #FF5733): ");
    scanf("%6s", hexColor);
}

// The grand quest to convert the hex color to RGB
int main() {
    char hexColor[7]; // Allocate space for the hexadecimal color code (plus the null terminator)
    Color color;

    // Collect the hex color from the user
    askForColor(hexColor);

    // Convert the mystical hex to RGB format
    color = hexToRGB(hexColor);
    
    // Display the results in the grand hall
    displayColor(color);

    // Display a farewell message, wishing clemency and tranquility
    printf("\nMay the colors of thine realm shine brightly and bring thee joy! Farewell!\n");

    return 0;
}