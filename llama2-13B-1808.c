//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Modular function to print a pattern
void print_pattern(int size, char pattern) {
    for (int i = 0; i < size; i++) {
        printf("%c", pattern);
    }
}

// Modular function to print a line of dashes
void print_line(int size) {
    for (int i = 0; i < size; i++) {
        printf("-");
    }
}

// Modular function to print a border
void print_border(int size) {
    for (int i = 0; i < size; i++) {
        printf("|");
    }
    printf("\n");
}

// Main function
int main() {
    // Set the pattern, line size, and border size
    char pattern = '*';
    int line_size = 10;
    int border_size = 2;

    // Print the border
    print_border(border_size);

    // Print the line of dashes
    print_line(line_size);

    // Print the pattern
    print_pattern(line_size, pattern);

    // Print another line of dashes
    print_line(line_size);

    // Print another border
    print_border(border_size);

    return 0;
}