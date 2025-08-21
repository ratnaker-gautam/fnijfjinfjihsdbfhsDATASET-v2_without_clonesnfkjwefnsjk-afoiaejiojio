//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 20
#define MAX_HEX_COLOR_LENGTH 7
#define RGB_COMPONENTS 3

// Function to convert RGB to Hexadecimal color code
void rgbToHex(int r, int g, int b, char *hexColor) {
    snprintf(hexColor, MAX_HEX_COLOR_LENGTH, "#%02X%02X%02X", r, g, b);
}

// Function to convert Hexadecimal to RGB
int hexToRgb(const char *hexColor, int *r, int *g, int *b) {
    if (sscanf(hexColor, "#%02x%02x%02x", r, g, b) != RGB_COMPONENTS) {
        fprintf(stderr, "Error: Invalid hex color format.\n");
        return -1;
    }
    return 0;
}

// Function to validate RGB values
int validateRgb(int r, int g, int b) {
    if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
        fprintf(stderr, "Error: RGB values must be in the range 0-255.\n");
        return -1;
    }
    return 0;
}

// Function to validate hex color code
int validateHexColor(const char *hexColor) {
    if (strlen(hexColor) != 7 || hexColor[0] != '#') {
        fprintf(stderr, "Error: Hex color code must be in the format #RRGGBB.\n");
        return -1;
    }
    return 0;
}

// Main function to interact with the user
int main() {
    int r, g, b;
    char hexColor[MAX_HEX_COLOR_LENGTH];
    char input[MAX_INPUT_LENGTH];
    int choice;

    printf("Welcome to the Color Code Converter!\n");
    printf("Choose an option:\n");
    printf("1. Convert RGB to Hex\n");
    printf("2. Convert Hex to RGB\n");
    printf("3. Exit\n");

    while (1) {
        printf("Enter your choice (1-3): ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            fprintf(stderr, "Error reading input.\n");
            continue;
        }
        choice = strtol(input, NULL, 10);

        switch (choice) {
            case 1:
                printf("Enter RGB values (format: R G B): ");
                if (fgets(input, sizeof(input), stdin) == NULL) {
                    fprintf(stderr, "Error reading input.\n");
                    continue;
                }
                if (sscanf(input, "%d %d %d", &r, &g, &b) != RGB_COMPONENTS) {
                    fprintf(stderr, "Error: Please enter three valid integers for RGB.\n");
                    continue;
                }

                if (validateRgb(r, g, b) == 0) {
                    rgbToHex(r, g, b, hexColor);
                    printf("Hex Color Code: %s\n", hexColor);
                }
                break;

            case 2:
                printf("Enter Hex color code (format: #RRGGBB): ");
                if (fgets(input, sizeof(input), stdin) == NULL) {
                    fprintf(stderr, "Error reading input.\n");
                    continue;
                }
                // Remove newline character if present
                input[strcspn(input, "\n")] = 0;

                if (validateHexColor(input) == 0) {
                    if (hexToRgb(input, &r, &g, &b) == 0) {
                        printf("RGB Values: R=%d, G=%d, B=%d\n", r, g, b);
                    }
                }
                break;

            case 3:
                printf("Exiting program. Goodbye!\n");
                exit(0);

            default:
                fprintf(stderr, "Invalid option. Please try again.\n");
                break;
        }
    }
    return 0;
}