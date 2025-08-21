//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1024
#define MAX_WORDS 1000

typedef struct Word {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

Word words[MAX_WORDS];
int wordCount = 0;

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}

int findWord(char *word) {
    for (int i = 0; i < wordCount; i++) {
        if (strcmp(words[i].word, word) == 0) {
            return i;
        }
    }
    return -1;
}

void addWord(char *word) {
    int index = findWord(word);
    if (index != -1) {
        words[index].count++;
    } else {
        if (wordCount < MAX_WORDS) {
            strcpy(words[wordCount].word, word);
            words[wordCount].count = 1;
            wordCount++;
        } else {
            fprintf(stderr, "Word limit exceeded. Cannot add more words.\n");
        }
    }
}

void processLine(char *line) {
    char *token = strtok(line, " \t\n");
    while (token != NULL) {
        toLowerCase(token);
        addWord(token);
        token = strtok(NULL, " \t\n");
    }
}

void sortWords() {
    for (int i = 0; i < wordCount - 1; i++) {
        for (int j = 0; j < wordCount - i - 1; j++) {
            if (words[j].count < words[j + 1].count) {
                Word temp = words[j];
                words[j] = words[j + 1];
                words[j + 1] = temp;
            }
        }
    }
}

void printWordFrequencies() {
    printf("\nWord Frequencies:\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

void freeMemory() {
    // No dynamic memory allocation was used, so nothing needs to be freed.
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        processLine(line);
    }

    fclose(file);
    
    sortWords();
    printWordFrequencies();
    freeMemory();
    
    return EXIT_SUCCESS;
}