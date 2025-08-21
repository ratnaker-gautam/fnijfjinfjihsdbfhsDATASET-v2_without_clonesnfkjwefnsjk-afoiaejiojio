//Falcon-180B DATASET v1.0 Category: Game ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 10

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

Word words[MAX_WORDS];

int word_count = 0;

void generate_word(char *word, int length) {
    int i;
    for (i = 0; i < length; i++) {
        word[i] = tolower(rand() % 26 + 'a');
    }
    word[length] = '\0';
}

int main() {
    srand(time(NULL));

    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        generate_word(words[i].word, rand() % MAX_WORD_LENGTH + 1);
        words[i].length = strlen(words[i].word);
    }

    printf("Welcome to the Word Game!\n");
    printf("You will be presented with %d words.\n", MAX_WORDS);
    printf("Type the word correctly and press enter to move on.\n");

    int score = 0;
    int lives = 5;

    while (lives > 0) {
        int index = rand() % MAX_WORDS;
        printf("Word %d: ", index+1);
        Word current_word = words[index];
        char guess[MAX_WORD_LENGTH];
        int guess_length = 0;
        int correct_guesses = 0;

        while (guess_length < current_word.length && lives > 0) {
            printf("Guess: ");
            scanf("%s", guess);
            guess[guess_length] = '\0';

            if (strcmp(guess, current_word.word) == 0) {
                correct_guesses++;
                printf("Correct!\n");
            } else {
                printf("Incorrect.\n");
            }

            if (correct_guesses == current_word.length) {
                printf("You win!\n");
                score++;
                break;
            } else if (guess_length == current_word.length) {
                printf("You lose.\n");
                lives--;
            }

            guess_length++;
        }

        if (lives == 0) {
            printf("Game over. Your score is %d.\n", score);
            break;
        }
    }

    return 0;
}