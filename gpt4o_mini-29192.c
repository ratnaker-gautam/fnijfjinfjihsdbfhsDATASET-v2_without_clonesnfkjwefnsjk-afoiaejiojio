//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert RGB to HEX
void rgbToHex(int r, int g, int b, char *hex) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

// Function to convert HEX to RGB
int hexToRgb(const char *hex, int *r, int *g, int *b) {
    if (hex[0] != '#') return 0;
    return sscanf(hex + 1, "%02x%02x%02x", r, g, b);
}

// Function to display menu options
void displayMenu() {
    printf("\nColor Code Converter\n");
    printf("====================\n");
    printf("1. RGB to HEX\n");
    printf("2. HEX to RGB\n");
    printf("3. Exit\n");
    printf("Choose an option: ");
}

// Function to read input safely
void safeInput(char *buffer, size_t size) {
    fgets(buffer, size, stdin);
    buffer[strcspn(buffer, "\n")] = 0; // Remove newline character
}

// Main function to execute the program
int main() {
    int choice, r, g, b;
    char hex[8]; // Buffer for HEX value
    char inputHex[8]; // Buffer for input HEX value

    while (1) {
        displayMenu();
        
        // Get user choice
        scanf("%d", &choice);
        while(getchar() != '\n'); // Clear input buffer

        switch (choice) {
            case 1:
                printf("Enter RGB values (0-255) separated by spaces (e.g., 255 0 0): ");
                if (scanf("%d %d %d", &r, &g, &b) != 3) {
                    printf("Invalid input. Please enter three integers.\n");
                    while(getchar() != '\n'); // Clear input buffer
                    break;
                }
                while(getchar() != '\n'); // Clear input buffer
                
                if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
                    printf("RGB values must be between 0 and 255.\n");
                } else {
                    rgbToHex(r, g, b, hex);
                    printf("HEX: %s\n", hex);
                }
                break;

            case 2:
                printf("Enter HEX color code (e.g., #FF0000): ");
                safeInput(inputHex, sizeof(inputHex));

                if (hexToRgb(inputHex, &r, &g, &b)) {
                    printf("RGB: %d %d %d\n", r, g, b);
                } else {
                    printf("Invalid HEX input. Please ensure it starts with '#' and is followed by 6 hexadecimal digits.\n");
                }
                break;

            case 3:
                printf("Exiting the program. Goodbye!\n");
                exit(0); // Exit the program

            default:
                printf("Invalid choice. Please select a valid option.\n");
                break;
        }
    }
    return 0;
}