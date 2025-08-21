//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Color struct to hold RGB values
typedef struct {
    unsigned char r;
    unsigned char g;
    unsigned char b;
} Color;

// Function to convert RGB to Hexadecimal
void rgb_to_hex(const Color *color, char *hex_code) {
    sprintf(hex_code, "#%02X%02X%02X", color->r, color->g, color->b);
}

// Function to convert Hexadecimal to RGB
void hex_to_rgb(const char *hex_code, Color *color) {
    if (sscanf(hex_code + 1, "%2hhx%2hhx%2hhx", &color->r, &color->g, &color->b) != 3) {
        fprintf(stderr, "Invalid Hex Code: %s\n", hex_code);
        exit(EXIT_FAILURE);
    }
}

// Function to check the validity of a hexadecimal color code
int is_valid_hex(const char *hex_code) {
    return (hex_code[0] == '#' && 
            strlen(hex_code) == 7 && 
            strspn(hex_code + 1, "0123456789ABCDEFabcdef") == 6);
}

// Function to display color in terminal (if supported)
void display_color(const Color *color) {
    printf("\033[48;2;%d;%d;%dm ", color->r, color->g, color->b);
}

// Mind-bending color interaction interface
void color_interaction() {
    Color color;
    char hex_code[8];
    char option[10];

    printf("Welcome to the Mind-Bending Color Converter!\n");
    while(1) {
        printf("\nChoose an option:\n");
        printf("1. Convert RGB to Hex\n");
        printf("2. Convert Hex to RGB\n");
        printf("3. Display Color\n");
        printf("4. Exit\n");
        printf("Your choice: ");
        fgets(option, sizeof(option), stdin);

        switch(option[0]) {
            case '1':
                printf("Enter RGB values separated by spaces (r g b): ");
                if (scanf("%hhu %hhu %hhu", &color.r, &color.g, &color.b) == 3) {
                    rgb_to_hex(&color, hex_code);
                    printf("Hexadecimal: %s\n", hex_code);
                } else {
                    fprintf(stderr, "Invalid RGB input!\n");
                }
                // Clear input buffer
                while(getchar() != '\n');
                break;
                
            case '2':
                printf("Enter Hex code (e.g., #FFFFFF): ");
                fgets(hex_code, sizeof(hex_code), stdin);
                hex_code[strcspn(hex_code, "\n")] = '\0'; // Remove newline

                if (is_valid_hex(hex_code)) {
                    hex_to_rgb(hex_code, &color);
                    printf("RGB values: (%d, %d, %d)\n", color.r, color.g, color.b);
                } else {
                    fprintf(stderr, "Invalid Hex Code!\n");
                }
                break;
                
            case '3':
                printf("Displaying Color:\n");
                display_color(&color);
                printf("\033[0m\n"); // Reset color
                break;

            case '4':
                printf("Exiting... Goodbye!\n");
                exit(EXIT_SUCCESS);
                
            default:
                fprintf(stderr, "Invalid option! Try again.\n");
                break;
        }
    }
}

int main() {
    color_interaction();
    return 0;
}