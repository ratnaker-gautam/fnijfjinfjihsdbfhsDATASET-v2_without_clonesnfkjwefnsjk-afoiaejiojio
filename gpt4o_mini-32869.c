//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define BUFFER_SIZE 1024

// A structure to hold the word and its count
typedef struct WordCount {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

// Function prototypes
void processFile(const char *filename);
int isDelimiter(char ch);
void addWord(WordCount *words, int *wordCount, const char *newWord);
void printWordCounts(WordCount *words, int wordCount);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    processFile(argv[1]);

    return EXIT_SUCCESS;
}

void processFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    WordCount words[BUFFER_SIZE] = { {0} };
    char buffer[BUFFER_SIZE];
    int wordCount = 0;

    while (fgets(buffer, BUFFER_SIZE, file)) {
        char *token = strtok(buffer, " \n\t,.!?;:");

        while (token != NULL) {
            // Convert to lowercase for case-insensitive comparison
            for (int i = 0; token[i]; i++) {
                token[i] = tolower(token[i]);
            }

            addWord(words, &wordCount, token);
            token = strtok(NULL, " \n\t,.!?;:");
        }
    }

    fclose(file);
    printWordCounts(words, wordCount);
}

int isDelimiter(char ch) {
    return isspace(ch) || ch == ',' || ch == '.' || ch == '!' || 
           ch == '?' || ch == ';' || ch == ':';
}

void addWord(WordCount *words, int *wordCount, const char *newWord) {
    for (int i = 0; i < *wordCount; i++) {
        if (strcmp(words[i].word, newWord) == 0) {
            words[i].count++;
            return;
        }
    }

    if (*wordCount < BUFFER_SIZE) {
        strcpy(words[*wordCount].word, newWord);
        words[*wordCount].count = 1;
        (*wordCount)++;
    }
}

void printWordCounts(WordCount *words, int wordCount) {
    printf("\nWord counts:\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}