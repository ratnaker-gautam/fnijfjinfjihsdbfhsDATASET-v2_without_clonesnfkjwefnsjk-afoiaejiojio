//Falcon-180B DATASET v1.0 Category: Game ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 10

struct Word {
    char word[MAX_WORD_LENGTH];
    int length;
};

int main() {
    srand(time(NULL));
    struct Word word_list[MAX_WORDS];
    int num_words = 0;

    // Populate the word list
    for (int i = 0; i < MAX_WORDS; i++) {
        word_list[i].length = rand() % (MAX_WORD_LENGTH - 3) + 3;
        for (int j = 0; j < word_list[i].length; j++) {
            word_list[i].word[j] = rand() % 26 + 'a';
        }
        word_list[i].word[word_list[i].length] = '\0';
        num_words++;
    }

    // Sort the word list
    for (int i = 0; i < num_words - 1; i++) {
        for (int j = i + 1; j < num_words; j++) {
            if (word_list[i].length > word_list[j].length) {
                struct Word temp = word_list[i];
                word_list[i] = word_list[j];
                word_list[j] = temp;
            }
        }
    }

    // Print the word list
    printf("Word List:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s (%d letters)\n", word_list[i].word, word_list[i].length);
    }

    // Play the game
    char guess[MAX_WORD_LENGTH];
    int num_guesses = 0;
    int num_correct = 0;

    while (num_guesses < MAX_WORD_LENGTH) {
        printf("Guess a word: ");
        scanf("%s", guess);
        num_guesses++;

        int match = 0;
        for (int i = 0; i < num_words; i++) {
            if (strcmp(guess, word_list[i].word) == 0) {
                num_correct++;
                match = 1;
                break;
            }
        }

        if (!match) {
            printf("Incorrect guess.\n");
        } else {
            printf("Correct guess!\n");
        }
    }

    printf("Game over. You guessed %d out of %d words correctly.\n", num_correct, num_words);

    return 0;
}