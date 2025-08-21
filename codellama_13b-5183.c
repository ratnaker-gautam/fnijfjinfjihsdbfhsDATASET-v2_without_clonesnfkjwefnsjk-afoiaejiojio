//Code Llama-13B DATASET v1.0 Category: Spell checking ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    char input[100];
    char word[100];
    char guess[100];
    char *ptr;
    int i, j, k;
    int correct = 0;
    int incorrect = 0;
    int missed = 0;

    printf("Enter a sentence: ");
    fgets(input, sizeof(input), stdin);

    ptr = strtok(input, " ");
    while (ptr != NULL) {
        strcpy(word, ptr);
        printf("Enter a guess for the word '%s': ", word);
        fgets(guess, sizeof(guess), stdin);

        // Check if the guess is correct
        if (strcmp(word, guess) == 0) {
            correct++;
        } else {
            // Check if the guess is a substring of the word
            for (i = 0; i < strlen(word); i++) {
                for (j = 0; j < strlen(guess); j++) {
                    if (word[i] == guess[j]) {
                        correct++;
                        break;
                    }
                }
            }

            // Check if the guess is a substring of the word with one character miss
            for (i = 0; i < strlen(word); i++) {
                for (j = 0; j < strlen(guess); j++) {
                    if (word[i] == guess[j]) {
                        correct++;
                        break;
                    }
                }
            }

            // Check if the guess is a substring of the word with two characters miss
            for (i = 0; i < strlen(word); i++) {
                for (j = 0; j < strlen(guess); j++) {
                    if (word[i] == guess[j]) {
                        correct++;
                        break;
                    }
                }
            }
        }

        printf("Correct: %d\n", correct);
        printf("Incorrect: %d\n", incorrect);
        printf("Missed: %d\n", missed);

        ptr = strtok(NULL, " ");
    }

    return 0;
}