//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 10
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

void generate_random_word(char* word, int length) {
    for (int i = 0; i < length; i++) {
        char c = rand() % 26 + 'a';
        word[i] = c;
    }
    word[length] = '\0';
}

int main() {
    srand(time(NULL));

    Word words[MAX_WORDS];
    int num_words = 0;

    while (num_words < MAX_WORDS) {
        int length = rand() % 10 + 5;
        char word[MAX_WORD_LENGTH];
        generate_random_word(word, length);

        int found = 0;
        for (int i = 0; i < num_words; i++) {
            if (strcmp(word, words[i].word) == 0) {
                found = 1;
                break;
            }
        }

        if (!found) {
            strcpy(words[num_words].word, word);
            words[num_words].length = length;
            num_words++;
        }
    }

    int total_correct = 0;
    int total_incorrect = 0;

    for (int i = 0; i < num_words; i++) {
        char input[MAX_WORD_LENGTH];
        printf("Word %d: ", i+1);
        scanf("%s", input);

        if (strcmp(input, words[i].word) == 0) {
            total_correct++;
        } else {
            total_incorrect++;
        }
    }

    printf("Total Correct: %d\n", total_correct);
    printf("Total Incorrect: %d\n", total_incorrect);

    return 0;
}