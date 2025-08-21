//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: minimalist
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50

typedef struct Word {
    char word[WORD_LENGTH];
    int count;
} Word;

int main() {
    FILE *file;
    Word words[MAX_WORDS];
    int num_words = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Unable to open file.\n");
        exit(1);
    }

    char line[1024];
    char *token;

    while (fgets(line, sizeof(line), file)) {
        token = strtok(line, " ,.;:\"'()[]{}<>\t\n");
        while (token != NULL) {
            int i;
            for (i = 0; i < num_words; i++) {
                if (strcasecmp(token, words[i].word) == 0) {
                    words[i].count++;
                    break;
                }
            }

            if (i == num_words) {
                if (num_words < MAX_WORDS) {
                    strcpy(words[num_words].word, token);
                    words[num_words].count = 1;
                    num_words++;
                } else {
                    printf("Maximum number of words reached.\n");
                    break;
                }
            }

            token = strtok(NULL, " ,.;:\"'()[]{}<>\t\n");
        }
    }

    fclose(file);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}