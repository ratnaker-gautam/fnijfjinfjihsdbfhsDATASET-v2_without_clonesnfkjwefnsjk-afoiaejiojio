//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert RGB color code to hexadecimal
void rgb_to_hex(int r, int g, int b, char *hex) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

// Function to convert hexadecimal color code to RGB
void hex_to_rgb(char *hex, int *r, int *g, int *b) {
    char color[7];
    strncpy(color, hex, 7);
    sscanf(color, "#%02X%02X%02X", r, g, b);
}

int main() {
    char input[50], output[9];
    int choice, r, g, b;

    // Menu options
    printf("Color Code Converter\n");
    printf("1. RGB to Hexadecimal\n");
    printf("2. Hexadecimal to RGB\n");
    printf("3. Exit\n");

    // Input validation loop
    do {
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                // RGB to Hexadecimal
                printf("\nEnter the RGB color code (RRGGBB): ");
                scanf("%s", input);

                // Convert RGB to hexadecimal
                rgb_to_hex(atoi(input), atoi(input + 3), atoi(input + 6), output);

                // Display the result
                printf("\nThe hexadecimal color code is: %s\n", output);
                break;

            case 2:
                // Hexadecimal to RGB
                printf("\nEnter the hexadecimal color code (#RRGGBB): ");
                scanf("%s", input);

                // Convert hexadecimal to RGB
                hex_to_rgb(input, &r, &g, &b);

                // Display the result
                printf("\nThe RGB color code is: %d, %d, %d\n", r, g, b);
                break;

            case 3:
                // Exit
                printf("\nExiting...\n");
                break;

            default:
                // Invalid input
                printf("\nInvalid choice! Please try again.\n");
        }

    } while (choice!= 3);

    return 0;
}