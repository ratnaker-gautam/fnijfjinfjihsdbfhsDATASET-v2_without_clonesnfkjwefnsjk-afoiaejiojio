//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert RGB to hexadecimal
void rgbToHex(int r, int g, int b, char* hex) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

// Function to convert hexadecimal to RGB
void hexToRgb(char* hex, int* r, int* g, int* b) {
    sscanf(hex, "#%02X%02X%02X", r, g, b);
}

int main() {
    char input[100];
    char output[100];
    int choice;

    // Sherlock Holmes style intro
    printf("\nWelcome to the C Color Code Converter, my dear Watson!\n");
    printf("This program will assist you in your investigations by converting\n");
    printf("colors between RGB and hexadecimal formats.\n\n");

    // Main menu loop
    while(1) {
        printf("\nPlease select an option:\n");
        printf("1. Convert RGB to hexadecimal\n");
        printf("2. Convert hexadecimal to RGB\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                // Convert RGB to hexadecimal
                printf("\nEnter the red value (0-255): ");
                scanf("%d", &input[0]);
                printf("Enter the green value (0-255): ");
                scanf("%d", &input[1]);
                printf("Enter the blue value (0-255): ");
                scanf("%d", &input[2]);
                rgbToHex(input[0], input[1], input[2], output);
                printf("\nThe hexadecimal code for this color is: %s\n\n", output);
                break;

            case 2:
                // Convert hexadecimal to RGB
                printf("\nEnter the hexadecimal code: ");
                scanf("%s", input);
                hexToRgb(input, &output[0], &output[1], &output[2]);
                printf("\nThe RGB values for this color are:\n");
                printf("Red: %d\n", output[0]);
                printf("Green: %d\n", output[1]);
                printf("Blue: %d\n\n", output[2]);
                break;

            case 3:
                // Exit program
                printf("\nThank you for using the C Color Code Converter, Watson!\n");
                exit(0);

            default:
                // Invalid input
                printf("\nInvalid option selected.\n");
        }
    }

    return 0;
}