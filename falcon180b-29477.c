//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// function to convert RGB colors to hexadecimal format
void rgb_to_hex(unsigned char r, unsigned char g, unsigned char b, char *hex) {
    sprintf(hex, "#%02x%02x%02x", r, g, b);
}

// function to convert hexadecimal colors to RGB format
void hex_to_rgb(char *hex, unsigned char *r, unsigned char *g, unsigned char *b) {
    sscanf(hex, "#%02x%02x%02x", r, g, b);
}

// main function
int main() {
    char input[100];
    char output[100];
    char hex[100];
    int choice;
    int r, g, b;

    // intro message
    printf("Cyberpunk Color Code Converter\n");
    printf("-----------------------------\n");

    // main menu
    while (1) {
        printf("\nWhat would you like to do?\n");
        printf("1. Convert RGB to hexadecimal\n");
        printf("2. Convert hexadecimal to RGB\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            // get RGB values from user
            printf("Enter the red value (0-255): ");
            scanf("%d", &r);
            printf("Enter the green value (0-255): ");
            scanf("%d", &g);
            printf("Enter the blue value (0-255): ");
            scanf("%d", &b);

            // convert RGB to hexadecimal
            rgb_to_hex(r, g, b, hex);

            // display result
            printf("\nThe hexadecimal representation of (%d, %d, %d) is: %s\n", r, g, b, hex);
            break;

        case 2:
            // get hexadecimal value from user
            printf("Enter the hexadecimal color code: ");
            scanf("%s", input);

            // convert hexadecimal to RGB
            hex_to_rgb(input, &r, &g, &b);

            // display result
            printf("\nThe RGB representation of %s is: (%d, %d, %d)\n", input, r, g, b);
            break;

        case 3:
            printf("Exiting program...\n");
            exit(0);

        default:
            printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}