//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: single-threaded
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define MAX_WORDS 10000
#define WORD_LENGTH 50

typedef struct {
    char word[WORD_LENGTH];
    int count;
} Word;

void loadWords(FILE *file, Word words[MAX_WORDS]) {
    char line[1024];
    char *token;
    int i = 0;

    while (fgets(line, sizeof(line), file) != NULL) {
        token = strtok(line, " \t,\n\r.");
        while (token != NULL) {
            strcpy(words[i].word, token);
            words[i].count = 1;
            i++;
            token = strtok(NULL, " \t,\n\r.");
        }
    }
}

void updateWordCount(Word words[MAX_WORDS], int index) {
    words[index].count++;
}

int main(int argc, char *argv[]) {
    FILE *file;
    Word words[MAX_WORDS];
    int i, j, index;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    loadWords(file, words);
    fclose(file);

    for (i = 0; i < argc - 1; i++) {
        for (j = i + 1; j < MAX_WORDS; j++) {
            if (strcmp(words[i].word, argv[i + 1]) == 0) {
                index = i;
                updateWordCount(words, index);
                printf("Word '%s' found in the file and command-line arguments.\n", words[index].word);
                goto next_word;
            }
        }

        for (j = 0; j < argc - 1; j++) {
            if (strcmp(words[j].word, argv[i + 1]) == 0) {
                index = j;
                updateWordCount(words, index);
                printf("Word '%s' found in the command-line arguments.\n", words[index].word);
                break;
            }
        }

        // Add new word to the array if not found
        strcpy(words[i + MAX_WORDS - 1].word, argv[i + 1]);
        words[i + MAX_WORDS - 1].count = 1;

        updateWordCount(words, i + MAX_WORDS - 1);
        printf("Word '%s' is new, added to the array with count 1.\n", words[i + MAX_WORDS - 1].word);
    }

next_word:;

    // Display the word frequency counter
    for (i = 0; i < MAX_WORDS + argc - 1; i++) {
        if (words[i].count > 0) {
            printf("Word '%s': %d occurrences\n", words[i].word, words[i].count);
        }
    }

    return 0;
}