//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

// Function to convert RGB color code to hexadecimal
char* rgb_to_hex(int r, int g, int b) {
    char hex[7];
    sprintf(hex, "#%02X%02X%02X", r, g, b);
    return strdup(hex);
}

// Function to convert hexadecimal color code to RGB
void hex_to_rgb(char* hex, int* r, int* g, int* b) {
    if (strlen(hex)!= 7 || hex[0]!= '#') {
        *r = *g = *b = 0;
        return;
    }
    sscanf(hex+1, "%02X%02X%02X", r, g, b);
}

int main() {
    char input[100];
    int choice, r, g, b;

    // Menu options
    printf("Color Code Converter\n");
    printf("1. RGB to Hex\n");
    printf("2. Hex to RGB\n");
    printf("3. Exit\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch (choice) {
        case 1: // Convert RGB to Hex
            printf("Enter RGB values (R G B): ");
            scanf("%d %d %d", &r, &g, &b);
            char* hex = rgb_to_hex(r, g, b);
            printf("Hexadecimal value: %s\n", hex);
            free(hex);
            break;
        case 2: // Convert Hex to RGB
            printf("Enter Hexadecimal value: ");
            scanf("%s", input);
            hex_to_rgb(input, &r, &g, &b);
            printf("RGB values: %d %d %d\n", r, g, b);
            break;
        case 3: // Exit
            printf("Exiting program...\n");
            break;
        default:
            printf("Invalid choice!\n");
    }

    return 0;
}