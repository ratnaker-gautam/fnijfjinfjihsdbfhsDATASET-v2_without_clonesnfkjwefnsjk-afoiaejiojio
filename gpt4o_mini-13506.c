//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 256
#define MAX_WORD 50
#define MAX_WORDS 100

typedef struct {
    char word[MAX_WORD];
    int count;
} WordEntry;

void toLower(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int isWordChar(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

void extractWords(char *line, WordEntry *wordEntries, int *totalWords) {
    char *token = strtok(line, " ,.!?;:\n");
    while (token != NULL) {
        toLower(token);
        int found = 0;

        for (int i = 0; i < *totalWords; i++) {
            if (strcmp(wordEntries[i].word, token) == 0) {
                wordEntries[i].count++;
                found = 1;
                break;
            }
        }

        if (!found && *totalWords < MAX_WORDS) {
            strcpy(wordEntries[*totalWords].word, token);
            wordEntries[*totalWords].count = 1;
            (*totalWords)++;
        }

        token = strtok(NULL, " ,.!?;:\n");
    }
}

void sortWords(WordEntry *wordEntries, int totalWords) {
    for (int i = 0; i < totalWords - 1; i++) {
        for (int j = i + 1; j < totalWords; j++) {
            if (wordEntries[j].count > wordEntries[i].count) {
                WordEntry temp = wordEntries[i];
                wordEntries[i] = wordEntries[j];
                wordEntries[j] = temp;
            }
        }
    }
}

void printWordFrequencies(WordEntry *wordEntries, int totalWords) {
    printf("Word Frequencies:\n");
    for (int i = 0; i < totalWords; i++) {
        printf("%s: %d\n", wordEntries[i].word, wordEntries[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Unable to open file");
        return EXIT_FAILURE;
    }

    WordEntry wordEntries[MAX_WORDS];
    int totalWords = 0;

    char line[MAX_LINE];
    
    while (fgets(line, sizeof(line), file)) {
        extractWords(line, wordEntries, &totalWords);
    }

    fclose(file);
    
    sortWords(wordEntries, totalWords);
    printWordFrequencies(wordEntries, totalWords);

    return EXIT_SUCCESS;
}