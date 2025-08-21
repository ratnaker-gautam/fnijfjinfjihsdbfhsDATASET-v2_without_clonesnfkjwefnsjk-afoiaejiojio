//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HEX_COLOR_LENGTH 7
#define RGB_COLOR_LENGTH 3

// Function declarations
void hex_to_rgb(const char* hex_color, int* r, int* g, int* b);
void rgb_to_hex(int r, int g, int b, char* hex_color);
void display_menu();
void process_choice(int choice);

int main() {
    int choice;

    do {
        display_menu();
        printf("Enter your choice (1-3, 0 to exit): ");
        scanf("%d", &choice);
        
        process_choice(choice);
        
    } while(choice != 0);
    
    printf("Exiting the Color Code Converter. Goodbye!\n");
    return 0;
}

void display_menu() {
    printf("\n--- Color Code Converter ---\n");
    printf("1. Convert HEX to RGB\n");
    printf("2. Convert RGB to HEX\n");
    printf("3. Example Conversions\n");
    printf("0. Exit\n");
}

void process_choice(int choice) {
    if (choice == 1) {
        char hex_color[HEX_COLOR_LENGTH];
        int r, g, b;

        printf("Enter HEX color code (e.g., #FF5733): ");
        scanf("%s", hex_color);
        
        // Remove '#' if present
        if (hex_color[0] == '#') {
            memmove(hex_color, hex_color + 1, HEX_COLOR_LENGTH - 1);
            hex_color[HEX_COLOR_LENGTH - 1] = '\0';
        }

        hex_to_rgb(hex_color, &r, &g, &b);
        printf("RGB color code: (%d, %d, %d)\n", r, g, b);
    } else if (choice == 2) {
        int r, g, b;
        char hex_color[HEX_COLOR_LENGTH];

        printf("Enter RGB color code (e.g., 255 87 51): ");
        scanf("%d %d %d", &r, &g, &b);
        
        // Validate RGB values
        if ((r < 0 || r > 255) || (g < 0 || g > 255) || (b < 0 || b > 255)) {
            printf("RGB values must be between 0 and 255.\n");
            return;
        }

        rgb_to_hex(r, g, b, hex_color);
        printf("HEX color code: #%s\n", hex_color);
    } else if (choice == 3) {
        printf("\n--- Example Conversions ---\n");
        printf("1. #FF5733 to RGB: (255, 87, 51)\n");
        printf("2. RGB (255, 87, 51) to HEX: #FF5733\n");
        printf("3. #00FF00 to RGB: (0, 255, 0)\n");
        printf("4. RGB (0, 255, 0) to HEX: #00FF00\n");
    } else if (choice != 0) {
        printf("Invalid choice! Please select a valid option.\n");
    }
}

void hex_to_rgb(const char* hex_color, int* r, int* g, int* b) {
    if (strlen(hex_color) != 6) {
        fprintf(stderr, "ERROR: Invalid HEX color format. It must be 6 characters long (without #).\n");
        return;
    }
    
    sscanf(hex_color, "%2x%2x%2x", r, g, b);
}

void rgb_to_hex(int r, int g, int b, char* hex_color) {
    sprintf(hex_color, "%02X%02X%02X", r, g, b);
}