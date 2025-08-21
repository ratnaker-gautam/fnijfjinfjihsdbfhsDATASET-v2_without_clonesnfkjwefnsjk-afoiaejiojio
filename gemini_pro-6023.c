//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: creative
#include <stdio.h>
#include <stdlib.h>

// Macros for binary operations
#define SET_BIT(x, y) ((x) |= (1 << (y)))
#define CLEAR_BIT(x, y) ((x) &= ~(1 << (y)))
#define GET_BIT(x, y) (((x) >> (y)) & 1)
#define FLIP_BIT(x, y) ((x) ^= (1 << (y)))

// Array of colors
char *colors[] = {"Red", "Green", "Blue", "White", "Black"};

// Function to print the binary representation of a number
void print_binary(unsigned int num) {
    for (int i = 31; i >= 0; i--) {
        printf("%d", GET_BIT(num, i));
    }
    printf("\n");
}

// Function to set the color bits in a flag
unsigned int set_color_bits(unsigned int flag, char *color) {
    int color_index;
    for (color_index = 0; color_index < 5; color_index++) {
        if (!strcmp(color, colors[color_index])) {
            SET_BIT(flag, color_index);
        }
    }
    return flag;
}

// Function to print the colors represented by the flag
void print_colors(unsigned int flag) {
    for (int i = 0; i < 5; i++) {
        if (GET_BIT(flag, i)) {
            printf("%s ", colors[i]);
        }
    }
    printf("\n");
}

int main() {
    // Declare a flag variable
    unsigned int flag = 0;

    // Set the Red and Blue color bits
    flag = set_color_bits(flag, "Red");
    flag = set_color_bits(flag, "Blue");

    // Print the binary representation of the flag
    printf("Binary representation of the flag: ");
    print_binary(flag);

    // Print the colors represented by the flag
    printf("Colors represented by the flag: ");
    print_colors(flag);

    // Flip the Green color bit
    FLIP_BIT(flag, 1);

    // Print the updated binary representation of the flag
    printf("Updated binary representation of the flag: ");
    print_binary(flag);

    // Print the updated colors represented by the flag
    printf("Updated colors represented by the flag: ");
    print_colors(flag);

    return 0;
}