//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void hexToRGB(char hex[], int *r, int *g, int *b) {
    sscanf(hex, "#%02x%02x%02x", r, g, b);
}

void rgbToHex(int r, int g, int b, char hex[]) {
    sprintf(hex, "#%02x%02x%02x", r, g, b);
}

void displayGreetings() {
    printf("Greetings, noble traveler! Welcome to the Color Code Converter of yore.\n");
    printf("In this magical realm, I shall assist thee in thy quest to convert color codes.\n");
    printf("Provide thine color code in either hex or RGB format.\n\n");
}

void displayFarewell() {
    printf("Fare thee well, brave soul! May your colors forever shine bright!\n");
}

int main() {
    int r, g, b;
    char hex[8];
    int choice;
    
    displayGreetings();

    printf("Pray, choose thine method of conversion:\n");
    printf("1. Hexadecimal to RGB\n");
    printf("2. RGB to Hexadecimal\n");
    printf("Enter your choice (1 or 2): ");
    scanf("%d", &choice);
    
    if (choice == 1) {
        printf("Enter thy hex color code (e.g., #FF5733): ");
        scanf("%s", hex);
        
        hexToRGB(hex, &r, &g, &b);
        
        printf("Behold! The RGB values: R=%d, G=%d, B=%d\n\n", r, g, b);
        
    } else if (choice == 2) {
        printf("Enter thine RGB values (separated by a space): ");
        scanf("%d %d %d", &r, &g, &b);
        
        rgbToHex(r, g, b, hex);
        
        printf("Lo and behold! The Hex color code is: %s\n\n", hex);
        
    } else {
        printf("Alas! Thine choice is not recognized in this realm.\n");
    }

    displayFarewell();
    return 0;
}