//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function prototypes
void rgbToHex(int r, int g, int b, char *hex);
void hexToRgb(const char *hex, int *r, int *g, int *b);
void printColorInfo(int r, int g, int b, const char *hex);

int main() {
    int choice;
    char hex[7];
    int r, g, b;

    printf("Welcome to the Color Code Converter!\n");
    printf("Choose an option:\n");
    printf("1. RGB to HEX\n");
    printf("2. HEX to RGB\n");
    printf("3. Exit\n");

    while (1) {
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter RGB values (0-255) separated by spaces: ");
                scanf("%d %d %d", &r, &g, &b);

                if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
                    printf("Invalid RGB values! Please enter values between 0 and 255.\n");
                    break;
                }

                rgbToHex(r, g, b, hex);
                printColorInfo(r, g, b, hex);
                break;

            case 2:
                printf("Enter HEX value (without #): ");
                scanf("%6s", hex);

                if (strlen(hex) != 6) {
                    printf("Invalid HEX format! Please enter a 6 character hex code.\n");
                    break;
                }

                hexToRgb(hex, &r, &g, &b);
                printColorInfo(r, g, b, hex);
                break;

            case 3:
                printf("Exiting the Color Code Converter. Goodbye!\n");
                exit(0);

            default:
                printf("Invalid choice! Please select 1, 2, or 3.\n");
        }
    }

    return 0;
}

// Function to convert RGB to HEX
void rgbToHex(int r, int g, int b, char *hex) {
    sprintf(hex, "%02X%02X%02X", r, g, b);
}

// Function to convert HEX to RGB
void hexToRgb(const char *hex, int *r, int *g, int *b) {
    sscanf(hex, "%02X%02X%02X", r, g, b);
}

// Function to print color information
void printColorInfo(int r, int g, int b, const char *hex) {
    printf("Color Information:\n");
    printf("RGB: (%d, %d, %d)\n", r, g, b);
    printf("HEX: #%s\n", hex);
}