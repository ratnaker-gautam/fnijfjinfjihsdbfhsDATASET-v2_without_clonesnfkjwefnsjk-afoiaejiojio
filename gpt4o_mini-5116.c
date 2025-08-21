//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function prototypes
void rgbToHex(int r, int g, int b, char *hex);
void hexToRgb(const char *hex, int *r, int *g, int *b);
void displayMenu();
int getUserChoice();
void convertColor();
void handleInvalidChoice();

int main() {
    printf("======================================\n");
    printf("      Welcome to Color Code Converter  \n");
    printf("======================================\n");

    while (1) {
        displayMenu();
        int choice = getUserChoice();

        if (choice == 1) {
            convertColor();
        } else if (choice == 2) {
            printf("Exiting the program. Thank you for using the Color Code Converter!\n");
            break;
        } else {
            handleInvalidChoice();
        }
    }
    
    return 0;
}

void displayMenu() {
    printf("\nPlease choose an option:\n");
    printf("1. Convert RGB to Hexadecimal\n");
    printf("2. Exit\n");
    printf("Your choice: ");
}

int getUserChoice() {
    int choice;
    scanf("%d", &choice);
    return choice;
}

void convertColor() {
    char input[10];
    int r, g, b;
    char hex[7];

    // Prompt for conversion from RGB to Hex
    printf("Enter RGB values separated by space (e.g. 255 255 255): ");
    fgets(input, sizeof(input), stdin);
    
    // Use strtok to parse and convert RGB values
    char *token = strtok(input, " ");
    r = atoi(token);
    token = strtok(NULL, " ");
    g = atoi(token);
    token = strtok(NULL, " ");
    b = atoi(token);

    if ((r < 0 || r > 255) || (g < 0 || g > 255) || (b < 0 || b > 255)) {
        printf("Invalid RGB values! Each value should be between 0 and 255.\n");
        return;
    }
    
    // Perform the conversion
    rgbToHex(r, g, b, hex);
    
    printf("The hexadecimal representation is: #%s\n", hex);
}

void rgbToHex(int r, int g, int b, char *hex) {
    sprintf(hex, "%02X%02X%02X", r, g, b);
}

void handleInvalidChoice() {
    printf("Invalid choice! Please enter 1 or 2.\n");
}

void hexToRgb(const char *hex, int *r, int *g, int *b) {
    // Convert a hex color code to RGB
    sscanf(hex, "%2X%2X%2X", r, g, b);
}

void convertHexToRgb() {
    char hex[7];
    int r, g, b;

    // Prompt for hex input
    printf("Enter Hexadecimal color code (e.g. #FFFFFF): ");
    scanf("%s", hex);

    // Remove '#' if present
    if (hex[0] == '#') {
        memmove(hex, hex + 1, strlen(hex));
    }

    if (strlen(hex) != 6) {
        printf("Invalid hex format! Please enter a six-digit hex color code.\n");
        return;
    }

    // Perform the conversion
    hexToRgb(hex, &r, &g, &b);
    printf("The RGB representation is: (%d, %d, %d)\n", r, g, b);
}