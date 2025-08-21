//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

#define MAX_COLOR_VALUE 255

// Function prototypes
void rgb_to_hex(int r, int g, int b, char *hex);
void hex_to_rgb(const char *hex, int *r, int *g, int *b);
void convert_color(int choice);

int main() {
    int choice;
    
    printf("Color Code Converter\n");
    printf("---------------------\n");
    printf("1. RGB to Hex\n");
    printf("2. Hex to RGB\n");
    printf("Enter your choice (1 or 2): ");
    
    if (scanf("%d", &choice) != 1) {
        fprintf(stderr, "Invalid input. Exiting.\n");
        return EXIT_FAILURE;
    }
    
    convert_color(choice);
    
    return EXIT_SUCCESS;
}

void convert_color(int choice) {
    if (choice == 1) {
        int r, g, b;
        char hex[7];
        
        printf("Enter Red (0-255): ");
        scanf("%d", &r);
        printf("Enter Green (0-255): ");
        scanf("%d", &g);
        printf("Enter Blue (0-255): ");
        scanf("%d", &b);
        
        if (r < 0 || r > MAX_COLOR_VALUE || g < 0 || g > MAX_COLOR_VALUE || b < 0 || b > MAX_COLOR_VALUE) {
            fprintf(stderr, "Color values must be in the range 0-255. Exiting.\n");
            return;
        }
        
        rgb_to_hex(r, g, b, hex);
        
        printf("Hex Color Code: #%s\n", hex);
        
    } else if (choice == 2) {
        char hex[7];
        int r, g, b;
        
        printf("Enter Hex Color Code (without #): ");
        scanf("%6s", hex);
        
        if (strlen(hex) != 6) {
            fprintf(stderr, "Hex code must be 6 characters long. Exiting.\n");
            return;
        }
        
        hex_to_rgb(hex, &r, &g, &b);
        
        printf("RGB Color Code: (%d, %d, %d)\n", r, g, b);
        
    } else {
        fprintf(stderr, "Invalid choice. Exiting.\n");
    }
}

void rgb_to_hex(int r, int g, int b, char *hex) {
    sprintf(hex, "%02X%02X%02X", r, g, b);
}

void hex_to_rgb(const char *hex, int *r, int *g, int *b) {
    sscanf(hex, "%02X%02X%02X", r, g, b);
}