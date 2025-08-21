//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

// Function prototypes
void rgbToHex(int r, int g, int b, char *hex);
void hexToRgb(const char *hex, int *r, int *g, int *b);
void printColor(int r, int g, int b);

int main() {
    int choice;
    char hex[8];
    int r, g, b;

    printf("Welcome to Alan Turing's Color Code Converter!\n");
    printf("You can convert between RGB and Hex color codes.\n");
    printf("Choose an option:\n");
    printf("1. RGB to Hex\n");
    printf("2. Hex to RGB\n");
    printf("3. Exit\n");
    
    while(1) {
        printf("Please enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter RGB values (0-255) separated by spaces: ");
                scanf("%d %d %d", &r, &g, &b);

                if (r < 0 || g < 0 || b < 0 || r > 255 || g > 255 || b > 255) {
                    printf("Invalid RGB values! Please enter values between 0 and 255.\n");
                } else {
                    rgbToHex(r, g, b, hex);
                    printf("The Hex color code is: %s\n", hex);
                }
                break;

            case 2:
                printf("Enter Hex color code (format: #RRGGBB): ");
                scanf("%s", hex);
                
                if (hex[0] != '#' || strlen(hex) != 7) {
                    printf("Invalid Hex format! Please include '#' followed by 6 hex digits.\n");
                } else {
                    hexToRgb(hex, &r, &g, &b);
                    printf("The RGB color code is: (%d, %d, %d)\n", r, g, b);
                    printColor(r, g, b);
                }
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

// Function to convert RGB to Hex
void rgbToHex(int r, int g, int b, char *hex) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

// Function to convert Hex to RGB
void hexToRgb(const char *hex, int *r, int *g, int *b) {
    sscanf(hex + 1, "%02X%02X%02X", r, g, b);
}

// Function to print the RGB color in a simple representation
void printColor(int r, int g, int b) {
    printf("Displaying color: \n");
    printf("        \n");
    printf("        \n");
    printf("        \n");
    printf("\033[48;2;%d;%d;%dm ", r, g, b);  // change background color
    printf("        \n");
    printf("\033[0m");  // reset formatting
}