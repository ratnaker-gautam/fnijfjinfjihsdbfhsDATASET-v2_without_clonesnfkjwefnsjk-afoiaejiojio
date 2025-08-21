//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

int isPunctuation(char c) {
    return ispunct(c) || isspace(c);
}

void addWord(WordFrequency frequencies[], int *count, const char *word) {
    for (int i = 0; i < *count; i++) {
        if (strcmp(frequencies[i].word, word) == 0) {
            frequencies[i].frequency++;
            return;
        }
    }
    strcpy(frequencies[*count].word, word);
    frequencies[*count].frequency = 1;
    (*count)++;
}

void printFrequencies(const WordFrequency frequencies[], int count) {
    printf("\nWord Frequencies:\n");
    for (int i = 0; i < count; i++) {
        printf("%s: %d\n", frequencies[i].word, frequencies[i].frequency);
    }
}

void sortFrequencies(WordFrequency frequencies[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (frequencies[j].frequency < frequencies[j + 1].frequency) {
                WordFrequency temp = frequencies[j];
                frequencies[j] = frequencies[j + 1];
                frequencies[j + 1] = temp;
            }
        }
    }
}

void processTextFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    WordFrequency frequencies[MAX_WORDS];
    int wordCount = 0;

    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, " \n");
        while (token != NULL) {
            char word[MAX_WORD_LENGTH];
            int j = 0;
            for (int i = 0; token[i]; i++) {
                if (!isPunctuation(token[i])) {
                    word[j++] = token[i];
                }
            }
            word[j] = '\0';

            toLowerCase(word);
            if (strlen(word) > 0) {
                addWord(frequencies, &wordCount, word);
            }
            token = strtok(NULL, " \n");
        }
    }

    fclose(file);
    
    sortFrequencies(frequencies, wordCount);
    
    printFrequencies(frequencies, wordCount);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    processTextFile(argv[1]);
    return 0;
}