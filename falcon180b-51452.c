//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WORD_COUNT 10

char *words[] = {"apple", "banana", "cherry", "date", "elderberry", "fig", "grape", "honeydew", "kiwi", "lemon"};

int main() {
    srand(time(NULL));
    int index = rand() % WORD_COUNT;
    char *word = words[index];

    printf("Welcome to the C Typing Speed Test!\n\n");
    printf("You will be typing the word: %s\n", word);
    printf("Press enter to begin...\n");

    getchar();

    int correct = 0, incorrect = 0;
    int total_chars = strlen(word);
    int current_char = 0;
    int time_left = 60;

    while (time_left > 0 && current_char < total_chars) {
        char c = getchar();

        if (c == word[current_char]) {
            correct++;
        } else {
            incorrect++;
        }

        current_char++;

        if (current_char == total_chars) {
            printf("\nYou finished in %d seconds!\n", time_left);
            printf("Correct characters: %d\n", correct);
            printf("Incorrect characters: %d\n", incorrect);
            break;
        }

        if (time_left == 30) {
            printf("\nTime's almost up! 30 seconds left...\n");
        }

        if (time_left == 10) {
            printf("\nLast chance! 10 seconds left...\n");
        }

        time_left--;
    }

    if (current_char < total_chars) {
        printf("\nTime's up! The word was: %s\n", word);
    }

    return 0;
}