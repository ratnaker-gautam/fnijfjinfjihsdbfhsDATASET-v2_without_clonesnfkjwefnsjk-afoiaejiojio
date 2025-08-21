//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: lively
#include <stdio.h>
#include <stdlib.h>

// Function to convert RGB values to hexadecimal format
void rgb_to_hex(int r, int g, int b, char *hex) {
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

// Function to convert hexadecimal format to RGB values
void hex_to_rgb(char *hex, int *r, int *g, int *b) {
    sscanf(hex, "#%02X%02X%02X", r, g, b);
}

// Function to get a valid color input from the user
void get_color(char *prompt, char *color) {
    printf("%s: ", prompt);
    scanf("%s", color);

    // Convert the input to uppercase
    for (int i = 0; i < strlen(color); i++) {
        color[i] = toupper(color[i]);
    }
}

int main() {
    char input_color[10];
    char output_color[10];

    printf("Welcome to the Color Code Converter!\n\n");

    // Get the input color from the user
    printf("Enter a color in any format (RGB, RGBA, HEX, HEXA): ");
    get_color("Input Color", input_color);

    // Convert the input color to uppercase
    for (int i = 0; i < strlen(input_color); i++) {
        input_color[i] = toupper(input_color[i]);
    }

    // Convert the input color to RGB values
    int r, g, b;
    sscanf(input_color, "%d,%d,%d", &r, &g, &b);

    // Convert RGB values to hexadecimal format
    char hex[10];
    rgb_to_hex(r, g, b, hex);

    // Display the output color in hexadecimal format
    printf("\nThe hexadecimal code for %s is: %s\n\n", input_color, hex);

    // Convert the hexadecimal format to RGB values
    int hex_r, hex_g, hex_b;
    hex_to_rgb(hex, &hex_r, &hex_g, &hex_b);

    // Display the output color in RGB format
    printf("The RGB values for %s are: %d, %d, %d\n", input_color, hex_r, hex_g, hex_b);

    return 0;
}