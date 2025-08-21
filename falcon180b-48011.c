//Falcon-180B DATASET v1.0 Category: Educational ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50
#define MIN_WORD_LENGTH 3

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} word_t;

void generate_random_word(word_t *word) {
    int length = rand() % (MAX_WORD_LENGTH - MIN_WORD_LENGTH + 1) + MIN_WORD_LENGTH;
    word->length = length;
    for (int i = 0; i < length; i++) {
        char c = rand() % 26 + 'a';
        word->word[i] = tolower(c);
    }
    word->word[length] = '\0';
}

int main() {
    srand(time(NULL));
    printf("Welcome to the Word Game!\n\n");

    word_t word;
    char input[MAX_WORD_LENGTH];
    int attempts = 0;
    int correct_guesses = 0;
    int total_guesses = 0;

    generate_random_word(&word);

    while (attempts < 10) {
        printf("Attempts remaining: %d\n", 10 - attempts);
        printf("Guesses so far: %s\n", word.word);
        printf("Enter your guess: ");
        fgets(input, MAX_WORD_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';

        total_guesses++;
        if (strcmp(input, word.word) == 0) {
            printf("Correct! You win!\n");
            break;
        } else if (strlen(input)!= word.length) {
            printf("Incorrect length.\n");
        } else {
            int matches = 0;
            for (int i = 0; i < word.length; i++) {
                if (tolower(input[i]) == tolower(word.word[i])) {
                    matches++;
                }
            }
            if (matches > correct_guesses) {
                correct_guesses = matches;
            }
        }
    }

    if (attempts == 10) {
        printf("Game over. The word was %s.\n", word.word);
    }

    return 0;
}