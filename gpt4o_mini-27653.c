//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

int addWord(WordCount words[], int *wordCount, const char *word) {
    for (int i = 0; i < *wordCount; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return 0;
        }
    }
    
    if (*wordCount < MAX_WORDS) {
        strcpy(words[*wordCount].word, word);
        words[*wordCount].count = 1;
        (*wordCount)++;
        return 1;
    }
    
    return -1; // Error: word limit reached
}

void printWordCounts(const WordCount words[], int wordCount) {
    printf("\nWord Frequency:\n");
    printf("----------------\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

void processFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        return;
    }

    WordCount words[MAX_WORDS];
    int wordCount = 0;
    char line[256];
    char word[MAX_WORD_LENGTH];

    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, " \n");
        while (token != NULL) {
            toLowerCase(token);
            if (addWord(words, &wordCount, token) == -1) {
                printf("Error: Reached maximum number of unique words\n");
                fclose(file);
                return;
            }
            token = strtok(NULL, " \n");
        }
    }

    fclose(file);
    printWordCounts(words, wordCount);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    processFile(argv[1]);
    return EXIT_SUCCESS;
}