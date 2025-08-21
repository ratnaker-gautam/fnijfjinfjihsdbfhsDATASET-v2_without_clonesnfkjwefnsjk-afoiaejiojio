//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: futuristic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORDS 100000
#define WORD_LENGTH 50

typedef struct Word {
    char str[WORD_LENGTH];
    int count;
} Word;

void processFile(FILE *file, Word words[MAX_WORDS]) {
    char line[1024];
    char *token;
    int index = 0;

    while (fgets(line, sizeof(line), file)) {
        token = strtok(line, " .,;:!?\t\n\r");
        while (token != NULL) {
            int lowerIndex = 0;
            for (int i = 0; i < index; i++) {
                if (strcmp(words[i].str, token) == 0) {
                    words[i].count++;
                    break;
                }
                lowerIndex += strlen(words[i].str) + 1;
            }

            if (index < MAX_WORDS - 1) {
                strcpy(words[index++].str, token);
                words[index - 1].count = 1;
            } else {
                Word *newWord = (Word *)realloc(words, sizeof(Word) * (index + 100));
                if (newWord == NULL) {
                    fprintf(stderr, "Out of memory\n");
                    exit(EXIT_FAILURE);
                }
                strcpy(newWord[index - 1].str, token);
                newWord[index - 1].count = 1;
                words = newWord;
                index++;
            }

            token = strtok(NULL, " .,;:!?\t\n\r");
        }
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    Word words[MAX_WORDS];

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    processFile(file, words);

    printf("Word count:\n");
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].str, words[i].count);
        }
    }

    free(words);
    fclose(file);

    return EXIT_SUCCESS;
}