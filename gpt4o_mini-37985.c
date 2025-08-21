//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: creative
#include <stdio.h>
#include <stdlib.h>

// Function to convert RGB to Hex
void rgb_to_hex(int r, int g, int b, char *hex){
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

// Function to convert Hex to RGB
void hex_to_rgb(const char *hex, int *r, int *g, int *b){
    sscanf(hex, "#%02X%02X%02X", r, g, b);
}

// Function to display menu
void display_menu() {
    printf("Welcome to the Color Code Converter!\n");
    printf("=====================================\n");
    printf("1. Convert RGB to Hex\n");
    printf("2. Convert Hex to RGB\n");
    printf("3. Exit\n");
}

int main() {
    int choice;
    int r, g, b;
    char hex[7]; // #RRGGBB format
    char continue_choice = 'y';

    while (continue_choice == 'y' || continue_choice == 'Y') {
        display_menu();
        printf("Enter your choice (1-3): ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter RGB values (0-255):\n");
                printf("Red: ");
                scanf("%d", &r);
                printf("Green: ");
                scanf("%d", &g);
                printf("Blue: ");
                scanf("%d", &b);
                
                if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
                    printf("Error: RGB values must be between 0 and 255.\n");
                } else {
                    rgb_to_hex(r, g, b, hex);
                    printf("Hexadecimal Code: %s\n", hex);
                }
                break;

            case 2:
                printf("Enter Hexadecimal color (e.g., #RRGGBB): ");
                scanf("%s", hex);
                
                if (hex[0] != '#' || strlen(hex) != 7) {
                    printf("Error: Please enter a valid Hex color code of the form #RRGGBB.\n");
                } else {
                    hex_to_rgb(hex, &r, &g, &b);
                    printf("RGB Values: Red: %d, Green: %d, Blue: %d\n", r, g, b);
                }
                break;

            case 3:
                printf("Exiting the Color Code Converter. Goodbye!\n");
                exit(0);
                break;

            default:
                printf("Invalid choice. Please choose between 1 and 3.\n");
                break;
        }

        // Ask the user if they want to continue
        printf("Do you want to continue? (y/n): ");
        scanf(" %c", &continue_choice);
    }

    return 0;
}