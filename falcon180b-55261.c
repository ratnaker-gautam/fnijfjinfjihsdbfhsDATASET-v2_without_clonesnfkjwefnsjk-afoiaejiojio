//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
    int found;
} Word;

void generate_word(Word* word) {
    char charset[] = "abcdefghijklmnopqrstuvwxyz";
    int i = 0;
    int length = rand() % 5 + 3;
    while (i < length) {
        word->word[i] = charset[rand() % strlen(charset)];
        i++;
    }
    word->length = length;
    word->found = 0;
}

void print_word(Word* word) {
    for (int i = 0; i < word->length; i++) {
        printf("_");
    }
    printf("\n");
}

void check_guess(char* guess, Word* word) {
    int i = 0;
    while (guess[i]!= '\0' && i < word->length) {
        if (tolower(guess[i]) == tolower(word->word[i])) {
            word->found = 1;
        }
        i++;
    }
}

int main() {
    srand(time(NULL));
    Word word;
    generate_word(&word);
    int lives = 7;
    char guess[MAX_WORD_LENGTH];
    while (lives > 0 &&!word.found) {
        printf("Lives left: %d\n", lives);
        printf("Current word: ");
        print_word(&word);
        printf("Guess a letter: ");
        scanf("%s", guess);
        check_guess(guess, &word);
        if (!word.found) {
            printf("Incorrect guess!\n");
            lives--;
        }
    }
    if (lives == 0) {
        printf("You lose!\n");
    } else {
        printf("You win!\n");
    }
    return 0;
}