//MISTRAL-7B DATASET v1.0 Category: Text Summarizer ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define WORD_LENGTH 50
#define MIN_FREQ 5

typedef struct {
    char word[WORD_LENGTH];
    int count;
} Word;

void readFile(const char *filename, Word words[]);
void summarize(Word words[]);
void writeFile(const char *outputFilename, Word words[]);

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <inputFile> <outputFile>\n", argv[0]);
        return 1;
    }

    Word words[MAX_WORDS];
    readFile(argv[1], words);
    summarize(words);
    writeFile(argv[2], words);

    return 0;
}

void readFile(const char *filename, Word words[]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        exit(1);
    }

    char line[1024];
    char *token;

    int index = 0;
    while (fgets(line, sizeof(line), file)) {
        token = strtok(line, " .,\n");
        while (token) {
            for (int i = 0; i < index; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    words[i].count++;
                    break;
                }
            }

            if (index < MAX_WORDS - 1) {
                strncpy(words[index].word, token, WORD_LENGTH);
                words[index].count = 1;
                index++;
            }

            token = strtok(NULL, " .,\n");
        }
    }

    fclose(file);
}

void summarize(Word words[]) {
    int size = indexOfLastElement(words, MAX_WORDS);

    for (int i = 0; i < size; i++) {
        if (words[i].count >= MIN_FREQ) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

void writeFile(const char *outputFilename, Word words[]) {
    FILE *file = fopen(outputFilename, "w");
    if (!file) {
        perror("Error creating output file");
        exit(1);
    }

    int size = indexOfLastElement(words, MAX_WORDS);

    for (int i = 0; i < size; i++) {
        fprintf(file, "%s: %d\n", words[i].word, words[i].count);
    }

    fclose(file);
}

int indexOfLastElement(Word *array, int size) {
    for (int i = size - 1; i >= 0; i--) {
        if (array[i].count > 0) {
            return i;
        }
    }

    return -1;
}