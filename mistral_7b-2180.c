//MISTRAL-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define WIDTH 40
#define HEIGHT 10

void generate_ascii_art(char art[][WIDTH], char input[], int length) {
    int i, j;
    char symbols[] = {'.', ':', '!', '*', 'o', 'e', '&', '#', '%', '@'};

    for (i = 0; i < length; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (j < (int)input[i] || (j >= (int)input[i] && isalpha(input[i]))) {
                art[i][j] = symbols[j % 10];
            } else {
                art[i][j] = ' ';
            }
        }
    }
}

int main() {
    char input[10][WIDTH];
    int i, j, length;
    char art[10][WIDTH];

    printf("Enter up to 10 lines of text:\n");

    for (i = 0; i < 10 && fgets(input[i], WIDTH, stdin) != NULL; i++) {
        length = strlen(input[i]);

        if (length > WIDTH - 1) {
            printf("Error: Line too long. Please enter a line with less than %d characters.\n", WIDTH - 1);
            continue;
        }

        generate_ascii_art(art, input[i], length);
    }

    printf("\nGenerated ASCII Art:\n");

    for (i = 0; i < 10; i++) {
        for (j = 0; j < WIDTH; j++) {
            putchar(art[i][j]);
        }
        putchar('\n');
    }

    return 0;
}