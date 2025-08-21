//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert RGB color code to hexadecimal format
void rgbToHex(int r, int g, int b, char* hex) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

// Function to convert hexadecimal color code to RGB format
void hexToRgb(char* hex, int* r, int* g, int* b) {
    if(strlen(hex) == 7 && hex[0] == '#') {
        sscanf(hex+1, "%02X%02X%02X", r, g, b);
    }
    else {
        printf("Invalid hexadecimal color code!\n");
        exit(0);
    }
}

int main() {
    char input[100];
    char output[9];
    int choice, r, g, b;

    // Menu-driven program to convert between RGB and hexadecimal color codes
    do {
        printf("\nColor Code Converter\n");
        printf("1. Convert RGB to Hexadecimal\n");
        printf("2. Convert Hexadecimal to RGB\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter the RGB color code (in the format R,G,B): ");
                scanf("%d,%d,%d", &r, &g, &b);
                rgbToHex(r, g, b, output);
                printf("The hexadecimal color code is: %s\n", output);
                break;

            case 2:
                printf("Enter the hexadecimal color code (in the format #RRGGBB): ");
                scanf("%s", input);
                hexToRgb(input, &r, &g, &b);
                printf("The RGB color code is: (%d,%d,%d)\n", r, g, b);
                break;

            case 3:
                printf("Exiting program...\n");
                break;

            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while(choice!= 3);

    return 0;
}