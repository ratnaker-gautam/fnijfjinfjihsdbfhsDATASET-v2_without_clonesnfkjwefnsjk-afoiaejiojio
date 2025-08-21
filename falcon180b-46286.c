//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the color codes
#define BLACK 0
#define RED 1
#define GREEN 2
#define YELLOW 3
#define BLUE 4
#define MAGENTA 5
#define CYAN 6
#define WHITE 7

// Define the color code names
char *color_names[] = {"Black", "Red", "Green", "Yellow", "Blue", "Magenta", "Cyan", "White"};

// Define the function to convert a color code to its name
char *color_name(int code) {
    if (code >= 0 && code <= 7) {
        return color_names[code];
    } else {
        return "Invalid Color Code";
    }
}

// Define the main function
int main() {
    // Initialize the variables
    int code, i;
    char input[100];

    // Print the prompt
    printf("Enter a color code: ");

    // Read the input
    fgets(input, 100, stdin);

    // Remove the newline character
    input[strcspn(input, "\n")] = '\0';

    // Convert the input to an integer
    code = atoi(input);

    // Check if the input is a valid color code
    if (code >= 0 && code <= 7) {
        // Print the color code and its name
        printf("Color code: %d\n", code);
        printf("Color name: %s\n", color_name(code));
    } else {
        // Print an error message
        printf("Invalid color code\n");
    }

    // Exit the program
    return 0;
}