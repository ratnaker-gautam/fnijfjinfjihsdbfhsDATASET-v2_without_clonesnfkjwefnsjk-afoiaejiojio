//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void convertToRGB(const char *hexCode, int *r, int *g, int *b) {
    if (hexCode[0] == '#') hexCode++; // Remove '#' if present
    sscanf(hexCode, "%2x%2x%2x", r, g, b);
}

void convertToHex(int r, int g, int b, char *hexCode) {
    sprintf(hexCode, "#%02X%02X%02X", r, g, b);
}

void showInstructions() {
    printf("Oh gentle wanderer, lend me thy ear,\n");
    printf("For I shall guide thee in colors so dear.\n");
    printf("Enter a hex code that starts with #, \n");
    printf("Or bid farewell and take thy leave, c'est la.\n");
}

int main() {
    char hexCode[8];
    int r, g, b;
    
    showInstructions();

    while (1) {
        printf("Pray, enter your hex color code: ");
        scanf("%7s", hexCode); // Read up to 7 characters to avoid overflow

        if (strcmp(hexCode, "farewell") == 0) {
            printf("A heart full of sorrow, I bid thee adieu!\n");
            break; // Exit the loop if 'farewell' is entered
        }

        if (hexCode[0] != '#' || strlen(hexCode) != 7) {
            printf("Alas! A hex code must begin with '#', and contain six characters anew.\n");
            continue; // Ask for input again
        }

        convertToRGB(hexCode, &r, &g, &b);
        printf("Thine RGB values, a love story revealed:\n");
        printf("Red: %d, Green: %d, Blue: %d\n", r, g, b);
        
        char newHexCode[8]; 
        convertToHex(r, g, b, newHexCode);
        printf("Thus transformed into fate, thy hex code anew: %s\n", newHexCode);
        printf("But hark! Enter another, or retire from this view...\n");
    }

    return 0;
}