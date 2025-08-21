//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 10
#define MAX_WORD_LENGTH 20
#define MAX_TIME 60

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

void generate_words(Word words[]) {
    srand(time(NULL));
    for (int i = 0; i < MAX_WORDS; i++) {
        int length = rand() % MAX_WORD_LENGTH + 5;
        char word[MAX_WORD_LENGTH];
        for (int j = 0; j < length; j++) {
            word[j] = rand() % 26 + 'a';
        }
        word[length] = '\0';
        strcpy(words[i].word, word);
        words[i].length = length;
    }
}

void print_words(Word words[]) {
    for (int i = 0; i < MAX_WORDS; i++) {
        printf("Word %d: %s\n", i + 1, words[i].word);
    }
}

int main(void) {
    Word words[MAX_WORDS];
    generate_words(words);
    print_words(words);

    char input[MAX_WORD_LENGTH];
    int total_words = 0, correct_words = 0, incorrect_words = 0, time_left = MAX_TIME;

    printf("Start typing the words:\n");

    while (time_left > 0) {
        printf("Time left: %d seconds\n", time_left);

        for (int i = 0; i < MAX_WORDS; i++) {
            if (words[i].length > 0) {
                printf("Word %d: ", i + 1);
                for (int j = 0; j < words[i].length; j++) {
                    printf("*");
                }
                printf("\n");
            }
        }

        fgets(input, MAX_WORD_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';

        for (int i = 0; i < MAX_WORDS; i++) {
            if (words[i].length > 0 && strcmp(input, words[i].word) == 0) {
                correct_words++;
                words[i].length = 0;
            } else if (words[i].length > 0) {
                incorrect_words++;
            }
        }

        total_words++;
        time_left--;
    }

    printf("You typed %d words, %d of which were correct.\n", total_words, correct_words);

    return 0;
}