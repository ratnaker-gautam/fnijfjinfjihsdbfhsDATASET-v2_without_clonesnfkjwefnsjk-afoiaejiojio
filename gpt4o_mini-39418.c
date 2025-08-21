//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFF_SIZE 7

// Function to convert RGB to Hex
void rgb_to_hex(int r, int g, int b, char *hex) {
    snprintf(hex, BUFF_SIZE, "#%02X%02X%02X", r, g, b);
}

// Function to convert Hex to RGB
void hex_to_rgb(const char *hex, int *r, int *g, int *b) {
    if (hex[0] == '#') {
        sscanf(hex + 1, "%02X%02X%02X", r, g, b);
    } else {
        sscanf(hex, "%02X%02X%02X", r, g, b);
    }
}

// Function to display the menu
void display_menu() {
    printf("\n--- Color Code Converter ---\n");
    printf("1. Convert RGB to Hex\n");
    printf("2. Convert Hex to RGB\n");
    printf("3. Exit\n");
    printf("---------------------------\n");
}

// The main function
int main() {
    int choice;
    int r, g, b;
    char hex[BUFF_SIZE];

    // The infinite loop of options and choices
    while (1) {
        display_menu();
        printf("Pray tell, noble traveler, what dost thou wish to do? ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter the valor of Red (0-255): ");
                scanf("%d", &r);
                printf("Enter the valor of Green (0-255): ");
                scanf("%d", &g);
                printf("Enter the valor of Blue (0-255): ");
                scanf("%d", &b);
                
                // Validate the values
                if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
                    printf("Alas! The values must be within the realm of 0 to 255.\n");
                } else {
                    rgb_to_hex(r, g, b, hex);
                    printf("Behold! The hex code thou seekest: %s\n", hex);
                }
                break;
            case 2:
                printf("Enter the hex code (e.g., #FF5733): ");
                scanf("%s", hex);
                
                // Validate the hex code
                if (strlen(hex) != 7) {
                    printf("Alas! The hex code must be of the form #XXXXXX.\n");
                } else {
                    hex_to_rgb(hex, &r, &g, &b);
                    printf("Hark!\nRed: %d\nGreen: %d\nBlue: %d\n", r, g, b);
                }
                break;
            case 3:
                printf("Fare thee well, noble traveler!\n");
                exit(0);
            default:
                printf("A confusion of choices! Please select again.\n");
        }
    }

    return 0;
}