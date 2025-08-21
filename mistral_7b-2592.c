//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50

typedef struct {
    char word[WORD_LENGTH];
    int count;
} Word;

int main(int argc, char *argv[]) {
    FILE *file;
    Word words[MAX_WORDS];

    // Romeo and Juliet, lovers of words
    if (argc != 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    int num_words = 0;
    char current_word[WORD_LENGTH];

    while (fscanf(file, "%s%*c", current_word) != EOF) {
        int i;
        for (i = 0; i < num_words; i++) {
            if (strcmp(words[i].word, current_word) == 0) {
                words[i].count++;
                break;
            }
        }

        if (i == num_words) {
            if (num_words >= MAX_WORDS) {
                printf("Too many words!\n");
                fclose(file);
                return 1;
            }

            strcpy(words[num_words].word, current_word);
            words[num_words++].count = 1;
        }

        for (int j = 0; j < WORD_LENGTH && current_word[j] != '\0'; j++) {
            current_word[j] = tolower(current_word[j]);
        }
    }

    fclose(file);

    // A star-crossed display of word counts
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}