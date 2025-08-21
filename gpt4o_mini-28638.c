//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: introspective
#include <stdio.h>
#include <stdlib.h>

void rgbToHex(int r, int g, int b, char *hexColor) {
    sprintf(hexColor, "#%02X%02X%02X", r, g, b);
}

void hexToRgb(const char *hexColor, int *r, int *g, int *b) {
    sscanf(hexColor, "#%02X%02X%02X", r, g, b);
}

void displayMenu() {
    printf("Color Code Converter\n");
    printf("--------------------\n");
    printf("1. RGB to HEX\n");
    printf("2. HEX to RGB\n");
    printf("3. Exit\n");
    printf("Choose an option: ");
}

int main() {
    int choice;
    char hexColor[8];
    int r, g, b;

    while (1) {
        displayMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter RGB values (0-255) separated by spaces: ");
                scanf("%d %d %d", &r, &g, &b);
                
                // Validate RGB range
                if ((r < 0 || r > 255) || (g < 0 || g > 255) || (b < 0 || b > 255)) {
                    printf("Invalid RGB values. Please enter values between 0 and 255.\n");
                    break;
                }

                rgbToHex(r, g, b, hexColor);
                printf("Hex Color Code: %s\n\n", hexColor);
                break;

            case 2:
                printf("Enter HEX color code (e.g., #FF5733): ");
                scanf("%s", hexColor);
                
                // Validate HEX format
                if (hexColor[0] != '#' || strlen(hexColor) != 7) {
                    printf("Invalid HEX format. Correct format is #RRGGBB.\n");
                    break;
                }

                hexToRgb(hexColor, &r, &g, &b);
                printf("RGB Values: R=%d, G=%d, B=%d\n\n", r, g, b);
                break;

            case 3:
                printf("Exiting the program. Goodbye!\n");
                exit(0);

            default:
                printf("Invalid choice. Please choose a valid option.\n\n");
                break;
        }
    }

    return 0;
}