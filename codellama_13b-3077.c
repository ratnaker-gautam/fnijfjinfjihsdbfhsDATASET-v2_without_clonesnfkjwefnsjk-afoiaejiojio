//Code Llama-13B DATASET v1.0 Category: Color Code Converter ; Style: artistic
// Color Code Converter
// By: [Your Name]
// Date: [Today's Date]

#include <stdio.h>
#include <stdlib.h>

int main() {
    char input[80];
    char output[80];
    int i, j;

    // Print the header
    printf("Welcome to the Color Code Converter!\n");
    printf("Enter a color code in the format RRGGBB and I will convert it to the corresponding name.\n");

    // Get the input color code
    printf("Enter a color code: ");
    fgets(input, 80, stdin);

    // Convert the input to uppercase
    for (i = 0; input[i] != '\0'; i++) {
        if (input[i] >= 'a' && input[i] <= 'z') {
            input[i] = input[i] - 32;
        }
    }

    // Check if the input is a valid color code
    if (input[0] != '#' || input[1] != 'R' || input[2] != 'R' || input[3] != 'G' || input[4] != 'G' || input[5] != 'B' || input[6] != 'B') {
        printf("Invalid color code. Please enter a valid color code in the format RRGGBB.\n");
        return 1;
    }

    // Convert the input to a hexadecimal number
    int code = strtol(&input[1], NULL, 16);

    // Check if the input is a valid hexadecimal number
    if (code < 0 || code > 0xFFFFFF) {
        printf("Invalid color code. Please enter a valid color code in the format RRGGBB.\n");
        return 1;
    }

    // Convert the hexadecimal number to a color name
    if (code == 0x000000) {
        strcpy(output, "Black");
    } else if (code == 0xFFFFFF) {
        strcpy(output, "White");
    } else if (code == 0xFF0000) {
        strcpy(output, "Red");
    } else if (code == 0x00FF00) {
        strcpy(output, "Green");
    } else if (code == 0x0000FF) {
        strcpy(output, "Blue");
    } else if (code == 0xFFFF00) {
        strcpy(output, "Yellow");
    } else if (code == 0xFF00FF) {
        strcpy(output, "Magenta");
    } else if (code == 0x00FFFF) {
        strcpy(output, "Cyan");
    } else {
        strcpy(output, "Other");
    }

    // Print the output
    printf("The color code %s is the color %s.\n", input, output);

    return 0;
}