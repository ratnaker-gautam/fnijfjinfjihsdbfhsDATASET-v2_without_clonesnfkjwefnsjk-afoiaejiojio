//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

// Function to convert RGB to hex
void rgbToHex(int r, int g, int b, char* hex) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

// Function to convert hex to RGB
void hexToRgb(char* hex, int* r, int* g, int* b) {
    sscanf(hex, "#%02X%02X%02X", r, g, b);
}

// Function to validate hex input
int isHex(char* hex) {
    int len = strlen(hex);
    if (len!= 7 && len!= 9) {
        return 0;
    }
    for (int i = 0; i < len; i++) {
        if (!isxdigit(hex[i])) {
            return 0;
        }
    }
    return 1;
}

// Function to validate RGB input
int isRgb(int r, int g, int b) {
    if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
        return 0;
    }
    return 1;
}

// Function to prompt user for input
void getInput(char* input, int maxLen) {
    printf("Enter %s (max %d characters): ", input, maxLen);
    fgets(input, maxLen, stdin);
    input[strcspn(input, "\n")] = '\0';
}

// Main function
int main() {
    char hexInput[9];
    char rgbInput[20];
    int r, g, b;

    // Prompt user for hex input
    printf("Enter hex color code: ");
    getInput(hexInput, 9);

    // Validate hex input
    if (!isHex(hexInput)) {
        printf("Invalid hex input.\n");
        return 1;
    }

    // Convert hex to RGB
    hexToRgb(hexInput, &r, &g, &b);

    // Prompt user for RGB input
    printf("Enter RGB color code (format: R,G,B): ");
    getInput(rgbInput, 20);

    // Validate RGB input
    if (!isRgb(r, g, b)) {
        printf("Invalid RGB input.\n");
        return 1;
    }

    // Convert RGB to hex
    rgbToHex(r, g, b, hexInput);

    // Print results
    printf("Hex color code: #%s\n", hexInput);
    printf("RGB color code: %d,%d,%d\n", r, g, b);

    return 0;
}