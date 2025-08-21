//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RGB_MAX 255
#define HEX_MAX_LENGTH 7 // "#RRGGBB" + null terminator
#define MAX_RESOURCES 5

// Function declarations
void rgbToHex(int r, int g, int b, char *hex);
void hexToRgb(const char *hex, int *r, int *g, int *b);
void showMenu();
void cleanInputStream();

int main() {
    int choice;
    char hex[HEX_MAX_LENGTH];
    int r, g, b;

    while (1) {
        showMenu();
        printf("Enter your choice (1-3): ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input, please try again.\n");
            cleanInputStream();
            continue;
        }

        switch (choice) {
            case 1: // Convert RGB to Hex
                printf("Enter RGB values (0-255 space-separated): ");
                if (scanf("%d %d %d", &r, &g, &b) != 3 || 
                    r < 0 || r > RGB_MAX || 
                    g < 0 || g > RGB_MAX || 
                    b < 0 || b > RGB_MAX) {
                    printf("Invalid RGB input. Please enter values between 0-255.\n");
                    cleanInputStream();
                    continue;
                }
                rgbToHex(r, g, b, hex);
                printf("The hexadecimal representation is: %s\n", hex);
                break;

            case 2: // Convert Hex to RGB
                printf("Enter Hex value (without #): ");
                if (scanf("%s", hex) != 1 || strlen(hex) != 6) {
                    printf("Invalid Hex input. Must be 6 characters.\n");
                    cleanInputStream();
                    continue;
                }
                hexToRgb(hex, &r, &g, &b);
                printf("The RGB representation is: R=%d, G=%d, B=%d\n", r, g, b);
                break;

            case 3: // Exit
                printf("Exiting the program.\n");
                exit(0);
                break;

            default:
                printf("Invalid choice. Please choose a valid option.\n");
        }
        cleanInputStream();
    }
    return 0;
}

void rgbToHex(int r, int g, int b, char *hex) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

void hexToRgb(const char *hex, int *r, int *g, int *b) {
    sscanf(hex, "%2x%2x%2x", r, g, b);
}

void showMenu() {
    printf("\n--- Color Code Converter ---\n");
    printf("1. Convert RGB to Hexadecimal\n");
    printf("2. Convert Hexadecimal to RGB\n");
    printf("3. Exit\n");
}

void cleanInputStream() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}