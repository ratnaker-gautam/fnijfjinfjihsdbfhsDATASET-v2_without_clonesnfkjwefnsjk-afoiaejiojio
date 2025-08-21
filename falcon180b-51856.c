//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORD_LENGTH 10
#define WORD_LIST "hello world Ada Lovelace programming language"
#define LETTERS "abcdefghijklmnopqrstuvwxyz"

struct word {
    char word[MAX_WORD_LENGTH];
    int length;
};

void generate_word(struct word *word) {
    int i;
    char c;

    for (i = 0; i < MAX_WORD_LENGTH; i++) {
        c = LETTERS[rand() % strlen(LETTERS)];
        word->word[i] = c;
        word->length = i + 1;
    }
}

int main() {
    struct word word;
    char *correct_word;
    char input_word[MAX_WORD_LENGTH];
    int i, j, correct_letters = 0, total_letters = 0;
    int start_time, end_time, elapsed_time;

    srand(time(NULL));
    generate_word(&word);
    correct_word = word.word;

    printf("Welcome to the Ada Lovelace Typing Speed Test!\n");
    printf("You will be typing the following word: ");
    for (i = 0; i < word.length; i++) {
        printf("*");
    }
    printf("\n");

    start_time = clock();
    while (1) {
        printf("Enter your guess: ");
        scanf("%s", input_word);

        total_letters += strlen(input_word);

        for (i = 0; i < word.length; i++) {
            if (input_word[i] == correct_word[i]) {
                correct_letters++;
            }
        }

        if (total_letters == word.length) {
            end_time = clock();
            elapsed_time = (end_time - start_time) / (double) CLOCKS_PER_SEC;
            printf("\nCorrect! You typed '%s' in %.2f seconds.\n", correct_word, elapsed_time);
            return 0;
        } else if (correct_letters == word.length) {
            printf("\nCorrect! You typed '%s'.\n", correct_word);
        } else {
            printf("\nIncorrect. Try again.\n");
        }
    }

    return 0;
}