//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
    // Declare variables
    int row, col, i, j;
    char ch;
    char word[10];
    char sentence[100];
    int score = 0;

    // Initialize the game board
    for (row = 0; row < HEIGHT; row++) {
        for (col = 0; col < WIDTH; col++) {
            sentence[row * WIDTH + col] = '.';
        }
    }

    // Print the game board
    for (row = 0; row < HEIGHT; row++) {
        for (col = 0; col < WIDTH; col++) {
            printf("%c", sentence[row * WIDTH + col]);
        }
        printf("\n");
    }

    // Get the user's word
    printf("Enter a word: ");
    fgets(word, 10, stdin);

    // Check if the word is valid
    for (i = 0; i < strlen(word); i++) {
        if (word[i] == ' ' || word[i] == '\n') {
            printf("Invalid word. Please enter a word without spaces or newlines.\n");
            return 1;
        }
    }

    // Find the word on the game board
    for (row = 0; row < HEIGHT; row++) {
        for (col = 0; col < WIDTH; col++) {
            if (sentence[row * WIDTH + col] == word[0]) {
                score++;
                sentence[row * WIDTH + col] = 'X';
                word[0] = '\0'; // Reset the word to avoid repeating the same letter
                break;
            }
        }
    }

    // Print the score
    printf("You found %d words.\n", score);

    // Get the user's next word
    printf("Enter another word: ");
    fgets(word, 10, stdin);

    // Repeat the game until the user quits
    while (1) {
        // Check if the user entered a word
        if (word[0] == '\0') {
            break;
        }

        // Find the word on the game board
        for (row = 0; row < HEIGHT; row++) {
            for (col = 0; col < WIDTH; col++) {
                if (sentence[row * WIDTH + col] == word[0]) {
                    score++;
                    sentence[row * WIDTH + col] = 'X';
                    word[0] = '\0'; // Reset the word to avoid repeating the same letter
                    break;
                }
            }
        }

        // Print the score
        printf("You found %d words.\n", score);
    }

    return 0;
}