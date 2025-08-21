//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define WORD_ARRAY_SIZE 100

struct Word {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main() {
    int num_words = 0;
    struct Word word_array[WORD_ARRAY_SIZE];

    char line[1024];
    char *token;

    while (fgets(line, sizeof(line), stdin) != NULL) {
        token = strtok(line, " \t\n\r.,;:!?");
        while (token != NULL) {
            int i;
            for (i = 0; i < num_words; i++) {
                if (strcmp(token, word_array[i].word) == 0) {
                    word_array[i].count++;
                    break;
                }
            }
            if (i == num_words) {
                if (num_words < WORD_ARRAY_SIZE) {
                    strcpy(word_array[num_words].word, token);
                    word_array[num_words].count = 1;
                    num_words++;
                } else {
                    printf("Warning: Array size exceeded.\n");
                    break;
                }
            }
            token = strtok(NULL, " \t\n\r.,;:!?");
        }
    }

    printf("\nWord Frequencies:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_array[i].word, word_array[i].count);
    }

    return 0;
}