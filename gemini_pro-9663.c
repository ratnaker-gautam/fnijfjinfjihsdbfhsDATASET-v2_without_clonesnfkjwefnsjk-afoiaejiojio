//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Welcome message
void welcome() {
    printf("*********************************************************************************\n");
    printf("*                                                                                 *\n");
    printf("*    Welcome to the most EPIC Color Code Converter you'll ever encounter!            *\n");
    printf("*    Get ready to transform those dull colors into vibrant masterpieces!             *\n");
    printf("*    Buckle up, my friend, and let's dive into the color-rific adventure!         *\n");
    printf("*                                                                                 *\n");
    printf("*********************************************************************************\n\n");
}

// Get user input for the color code
char *get_color_code() {
    char *color_code = (char *)malloc(sizeof(char) * 7);  // Allocate memory for the color code
    printf("Enter the color code you want to convert (e.g., #FF00FF): ");
    scanf("%s", color_code);  // Read the color code from the user
    return color_code;
}

// Convert the hexadecimal color code to RGB values
void hex_to_rgb(char *hex_color, int *r, int *g, int *b) {
    sscanf(hex_color, "#%02x%02x%02x", r, g, b);  // Extract the RGB values from the hex code
}

// Print the RGB values
void print_rgb(int r, int g, int b) {
    printf("Red: %d\n", r);  // Print the red value
    printf("Green: %d\n", g);  // Print the green value
    printf("Blue: %d\n", b);  // Print the blue value
}

// Convert the RGB values to a hexadecimal color code
char *rgb_to_hex(int r, int g, int b) {
    char *hex_color = (char *)malloc(sizeof(char) * 7);  // Allocate memory for the hex code
    sprintf(hex_color, "#%02x%02x%02x", r, g, b);  // Format the hex code from RGB values
    return hex_color;
}

// Print the converted hexadecimal color code
void print_hex(char *hex_color) {
    printf("Hexadecimal Color Code: %s\n", hex_color);  // Print the hex code
}

// Main function
int main() {
    welcome();  // Display the welcome message

    char *hex_color = get_color_code();  // Get the color code from the user

    int r, g, b;  // Declare variables to store RGB values
    hex_to_rgb(hex_color, &r, &g, &b);  // Convert the hex code to RGB values

    print_rgb(r, g, b);  // Print the RGB values

    char *new_hex_color = rgb_to_hex(r, g, b);  // Convert the RGB values back to a hex code

    print_hex(new_hex_color);  // Print the converted hexadecimal color code

    free(hex_color);  // Free the memory allocated for the color code
    free(new_hex_color);  // Free the memory allocated for the new hex code
    return 0;
}