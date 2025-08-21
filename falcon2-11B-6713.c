//Falcon2-11B DATASET v1.0 Category: Color Code Converter ; Style: single-threaded
#include <stdio.h>
#include <string.h>

int main() {
    char hex[3];
    char rgb[6];
    char r[3];
    char g[3];
    char b[3];
    
    printf("Enter a hex color code: ");
    fgets(hex, 3, stdin);
    if(strlen(hex)!= 3) {
        printf("Invalid input, please enter a valid hex color code.\n");
        return 1;
    }
    
    strcpy(rgb, "0x");
    strcat(rgb, hex);
    
    printf("Enter a red value: ");
    fgets(r, 3, stdin);
    if(strlen(r)!= 3) {
        printf("Invalid input, please enter a valid red value.\n");
        return 1;
    }
    
    strcpy(rgb, "0x");
    strcat(rgb, r);
    
    printf("Enter a green value: ");
    fgets(g, 3, stdin);
    if(strlen(g)!= 3) {
        printf("Invalid input, please enter a valid green value.\n");
        return 1;
    }
    
    strcpy(rgb, "0x");
    strcat(rgb, g);
    
    printf("Enter a blue value: ");
    fgets(b, 3, stdin);
    if(strlen(b)!= 3) {
        printf("Invalid input, please enter a valid blue value.\n");
        return 1;
    }
    
    strcpy(rgb, "0x");
    strcat(rgb, b);
    
    printf("Hex color code: %s\n", hex);
    printf("RGB color code: %s\n", rgb);
    
    return 0;
}