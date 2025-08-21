//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 20

// A method to convert a hexadecimal color code to RGB
void hexToRGB(const char *hex, int *r, int *g, int *b) {
    if (hex[0] == '#') {
        hex++;
    }
    sscanf(hex, "%2x%2x%2x", r, g, b);
}

// A method to convert RGB to a hexadecimal color code
void rgbToHex(int r, int g, int b, char *hex) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

// A method to print the result in a classic deduction format
void presentDeduction(const char *hex, int r, int g, int b) {
    printf("Elementary, my dear Watson.\n");
    printf("Upon examining the color code '%s', I deduce:\n", hex);
    printf("Red: %d, Green: %d, Blue: %d\n", r, g, b);
}

// The Investigator class will handle our color inquiries
typedef struct {
    char hex[MAX_LENGTH];
    int red;
    int green;
    int blue;
} Investigator;

// Function to handle the conversion process and detective work
void investigateColor(Investigator *investigator) {
    printf("Enter a hexadecimal color code (e.g., #FF5733): ");
    scanf("%s", investigator->hex);

    hexToRGB(investigator->hex, &investigator->red, &investigator->green, &investigator->blue);
    presentDeduction(investigator->hex, investigator->red, investigator->green, investigator->blue);
}

// Function to handle reverse inquiry of RGB to Hex
void investigateRGB(Investigator *investigator) {
    printf("Enter RGB values (separated by spaces, e.g., '255 87 51'): ");
    scanf("%d %d %d", &investigator->red, &investigator->green, &investigator->blue);

    rgbToHex(investigator->red, investigator->green, investigator->blue, investigator->hex);
    printf("Elementary, my dear Watson. The hexadecimal code for RGB(%d, %d, %d) is: %s\n",
           investigator->red, investigator->green, investigator->blue, investigator->hex);
}

// The main event where the illustrious deductions will take place
int main() {
    Investigator investigator;

    int choice;
    do {
        printf("\n--- Color Code Investigator ---\n");
        printf("1. Convert Hexadecimal to RGB\n");
        printf("2. Convert RGB to Hexadecimal\n");
        printf("3. Exit\n");
        printf("Select an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                investigateColor(&investigator);
                break;
            case 2:
                investigateRGB(&investigator);
                break;
            case 3:
                printf("Farewell, Watson. Until our next case.\n");
                break;
            default:
                printf("A rather grim choice, I must say. Choose wisely.\n");
        }
    } while (choice != 3);

    return 0;
}