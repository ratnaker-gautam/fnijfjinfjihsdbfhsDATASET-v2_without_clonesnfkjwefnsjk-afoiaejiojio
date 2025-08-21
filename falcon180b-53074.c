//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include <string.h>
#include <math.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

struct Word {
    char word[MAX_WORD_LENGTH];
    int length;
};

void generateWord(struct Word *word) {
    int i, j;
    char letters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

    for (i = 0; i < MAX_WORD_LENGTH; i++) {
        word->word[i] = letters[rand() % 26];
    }

    word->length = rand() % (MAX_WORD_LENGTH - 3) + 3;
}

void printWord(struct Word *word) {
    int i;

    for (i = 0; i < word->length; i++) {
        printf("%c", word->word[i]);
    }

    printf(" ");
}

int main() {
    int i, j, score = 0;
    char guess[MAX_WORD_LENGTH];
    struct Word word;

    srand(time(NULL));

    printf("Welcome to the Ada Lovelace Word Game!\n");
    printf("I will generate a word for you to guess.\n");
    printf("The word will be between 3 and %d letters long.\n", MAX_WORD_LENGTH);
    printf("You have %d guesses to get it right.\n", MAX_WORDS);

    for (i = 0; i < MAX_WORDS; i++) {
        generateWord(&word);
        printf("Guess #%d: ", i + 1);
        fgets(guess, MAX_WORD_LENGTH, stdin);

        for (j = 0; j < strlen(guess); j++) {
            if (tolower(guess[j]) == tolower(word.word[j])) {
                printf("Correct!\n");
            }
            else {
                printf("Incorrect.\n");
            }
        }

        if (i == MAX_WORDS - 1) {
            printf("Game over. The word was %s.\n", word.word);
        }
        else if (strcmp(guess, word.word) == 0) {
            printf("Congratulations! You guessed the word.\n");
            score += i + 1;
            break;
        }
    }

    printf("Your final score is %d.\n", score);

    return 0;
}