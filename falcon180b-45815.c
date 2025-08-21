//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int is_correct;
} word_t;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    word_t word;
    int num_correct_words = 0, num_misspelled_words = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        int i, j;
        char *token;
        word.is_correct = 1;

        token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            for (i = 0; i < strlen(token); i++) {
                if (!isalpha(token[i])) {
                    word.is_correct = 0;
                    break;
                }
            }
            if (word.is_correct) {
                strcpy(word.word, token);
            }
            token = strtok(NULL, " \t\n\r\f\v");
        }

        if (word.is_correct) {
            num_correct_words++;
        } else {
            num_misspelled_words++;
        }
    }

    printf("Total words: %d\n", num_correct_words + num_misspelled_words);
    printf("Correct words: %d\n", num_correct_words);
    printf("Misspelled words: %d\n", num_misspelled_words);

    return 0;
}