//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Function prototypes
void rgbToHex(int r, int g, int b);
void hexToRgb(const char *hex);
void rgbToHsl(int r, int g, int b);
void printMenu();
void clearInputBuffer();
int isHexColor(const char *hex);

// Main program
int main() {
    int choice;
    while (1) {
        printMenu();
        printf("Select an option (1-5) or 0 to exit: ");
        scanf("%d", &choice);
        clearInputBuffer();

        if (choice == 0) {
            break;
        }

        switch (choice) {
            case 1: {
                int r, g, b;
                printf("Enter R, G, B values (0-255) separated by spaces: ");
                scanf("%d %d %d", &r, &g, &b);
                clearInputBuffer();
                // Validate input
                if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
                    printf("Invalid RGB values. Please enter values between 0 and 255.\n");
                } else {
                    rgbToHex(r, g, b);
                }
                break;
            }
            case 2: {
                char hex[8];
                printf("Enter HEX color code (e.g. #ff5733): ");
                fgets(hex, sizeof(hex), stdin);
                hex[strcspn(hex, "\n")] = 0; // remove newline character
                // Validate hex input
                if (isHexColor(hex)) {
                    hexToRgb(hex);
                } else {
                    printf("Invalid HEX format. Please enter a valid HEX color code.\n");
                }
                break;
            }
            case 3: {
                int r, g, b;
                printf("Enter R, G, B values (0-255) separated by spaces: ");
                scanf("%d %d %d", &r, &g, &b);
                clearInputBuffer();
                if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
                    printf("Invalid RGB values. Please enter values between 0 and 255.\n");
                } else {
                    rgbToHsl(r, g, b);
                }
                break;
            }
            case 4:
                printf("Feature not implemented yet!\n");
                break;
            case 5:
                printf("Displaying color information feature not implemented yet!\n");
                break;
            default:
                printf("Invalid choice! Please select a valid option.\n");
        }
    }
    printf("Exiting the program.\n");
    return 0;
}

// Function to convert RGB to HEX
void rgbToHex(int r, int g, int b) {
    printf("Hex Color Code: #%02X%02X%02X\n", r, g, b);
}

// Function to convert HEX to RGB
void hexToRgb(const char *hex) {
    int r, g, b;
    if(sscanf(hex + 1, "%02x%02x%02x", &r, &g, &b) == 3) {
        printf("RGB Color: (%d, %d, %d)\n", r, g, b);
    } else {
        printf("Failed to convert HEX to RGB.\n");
    }
}

// Function to convert RGB to HSL
void rgbToHsl(int r, int g, int b) {
    double rNorm = r / 255.0;
    double gNorm = g / 255.0;
    double bNorm = b / 255.0;

    double max = fmax(rNorm, fmax(gNorm, bNorm));
    double min = fmin(rNorm, fmin(gNorm, bNorm));
    double h, s, l = (max + min) / 2.0;

    if (max == min) {
        h = s = 0; // Achromatic
    } else {
        double delta = max - min;
        s = (l > 0.5) ? delta / (2.0 - max - min) : delta / (max + min);
        
        if (max == rNorm) {
            h = (gNorm - bNorm) / delta + (gNorm < bNorm ? 6 : 0);
        } else if (max == gNorm) {
            h = (bNorm - rNorm) / delta + 2.0;
        } else {
            h = (rNorm - gNorm) / delta + 4.0;
        }
        h /= 6.0;
    }

    printf("HSL Color: (%.2f, %.2f, %.2f)\n", h * 360, s * 100, l * 100);
}

// Print the menu
void printMenu() {
    printf("\nColor Code Converter Menu:\n");
    printf("1. Convert RGB to HEX\n");
    printf("2. Convert HEX to RGB\n");
    printf("3. Convert RGB to HSL\n");
    printf("4. Feature not implemented\n");
    printf("5. Feature not implemented\n");
}

// Clear input buffer
void clearInputBuffer() {
    while (getchar() != '\n');
}

// Validate if the input is a proper HEX color code
int isHexColor(const char *hex) {
    return (strlen(hex) == 7 && hex[0] == '#' &&
            sscanf(hex + 1, "%02x%02x%02x", NULL, NULL, NULL) == 3);
}