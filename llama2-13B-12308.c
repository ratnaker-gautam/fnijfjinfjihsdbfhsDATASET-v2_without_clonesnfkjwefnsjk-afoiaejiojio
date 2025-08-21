//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: calm
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
    // Declare variables
    int i, j, x, y;
    char ch;
    char word[WIDTH];
    char sentence[HEIGHT][WIDTH];

    // Initialize variables
    for (i = 0; i < HEIGHT; i++) {
        sentence[i][0] = '\0';
    }

    // Print a calming background
    for (i = 0; i < WIDTH; i++) {
        printf("-");
    }
    printf("\n");

    // Print a soothing sentence
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            ch = sentence[i][j];
            if (ch == ' ') {
                printf(" ");
            } else {
                printf("%c", ch);
            }
        }
        printf("\n");
    }

    // Print a relaxing word
    for (i = 0; i < WIDTH; i++) {
        printf("%c", word[i]);
    }
    printf("\n");

    // Print a calming message
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            ch = sentence[i][j];
            if (ch == ' ') {
                printf(" ");
            } else {
                printf("%c", ch);
            }
        }
        printf("\n");
    }

    // Print a calming pattern
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            printf("-");
        }
        printf("\n");
    }

    return 0;
}