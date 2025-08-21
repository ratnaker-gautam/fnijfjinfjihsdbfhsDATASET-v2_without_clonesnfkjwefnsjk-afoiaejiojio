//MISTRAL-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define WIDTH 50
#define HEIGHT 10

typedef struct {
    char symbol;
    int ascii_code;
} symbol_t;

symbol_t symbols[26] = {
    {'A', 65},
    {'B', 66},
    {'C', 67},
    {'D', 68},
    {'E', 69},
    {'F', 70},
    {'G', 71},
    {'H', 72},
    {'I', 73},
    {'J', 74},
    {'K', 75},
    {'L', 76},
    {'M', 77},
    {'N', 78},
    {'O', 79},
    {'P', 80},
    {'Q', 81},
    {'R', 82},
    {'S', 83},
    {'T', 84},
    {'U', 85},
    {'V', 86},
    {'W', 87},
    {'X', 88},
    {'Y', 89},
    {'Z', 90}
};

void print_ascii_art(char input[WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (isspace(input[j])) {
                putchar(' ');
            } else {
                int index = 0;
                for (; index < 26; index++) {
                    if (input[j] == symbols[index].symbol) {
                        putchar(symbols[index].ascii_code + i * WIDTH + j);
                        break;
                    }
                }
            }
        }
        putchar('\n');
    }
}

int main() {
    char input[WIDTH];
    printf("Enter a string to convert to ASCII art (max 50 characters): ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0';
    print_ascii_art(input);
    return 0;
}