//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 20
#define MAX_WORD_COUNT 10
#define MIN_WORD_LENGTH 4
#define MAX_TRIES 3
#define DELAY 200000 // 200ms

struct word {
    char text[MAX_WORD_LENGTH + 1];
    int length;
};

void generate_word(struct word *word) {
    word->length = rand() % MAX_WORD_LENGTH + MIN_WORD_LENGTH;
    for (int i = 0; i < word->length; i++) {
        word->text[i] = rand() % 26 + 'a';
    }
    word->text[word->length] = '\0';
}

void print_word(const struct word *word) {
    for (int i = 0; i < word->length; i++) {
        printf("%c", toupper(word->text[i]));
    }
}

int main() {
    srand(time(NULL));
    struct word word;
    int score = 0;
    int tries = 0;

    printf("Welcome to the Medieval Typing Speed Test!\n");
    printf("Thou shalt type the words as they appear on the screen.\n");
    printf("Press ENTER to begin...\n");
    fflush(stdin);
    getchar();

    while (true) {
        generate_word(&word);
        int word_length = word.length;

        printf("\nType the following word: ");
        for (int i = 0; i < word_length; i++) {
            printf("%c", word.text[i]);
            usleep(DELAY);
        }
        printf("\n");

        char input[MAX_WORD_LENGTH + 1];
        fgets(input, MAX_WORD_LENGTH + 1, stdin);

        int correct = 0;
        for (int i = 0; i < word_length; i++) {
            if (input[i] == toupper(word.text[i])) {
                correct++;
            }
        }

        if (correct == word_length) {
            printf("Thou hast typed the word correctly!\n");
            score++;
        } else {
            printf("Thou hast made %d mistake(s) in the word.\n", word_length - correct);
        }

        if (++tries == MAX_TRIES) {
            break;
        }
    }

    printf("\nThy final score is: %d out of %d\n", score, MAX_WORD_COUNT);

    return 0;
}