//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int isWordCharacter(char c) {
    return isalnum(c) || c == '\'';
}

int isEndOfWord(char c) {
    return !isWordCharacter(c);
}

void countWords(FILE *file, WordCount *wordCounts, int *totalWords) {
    char buffer[256];
    *totalWords = 0;

    while (fgets(buffer, sizeof(buffer), file)) {
        char *token = strtok(buffer, " \n\t");

        while (token != NULL) {
            toLowerCase(token);
            (*totalWords)++;

            // Check if the word already exists in the array
            int found = 0;
            for (int i = 0; i < MAX_WORDS; i++) {
                if (strcmp(wordCounts[i].word, token) == 0) {
                    wordCounts[i].count++;
                    found = 1;
                    break;
                }
                if (wordCounts[i].word[0] == '\0') { // Empty word slot found
                    strcpy(wordCounts[i].word, token);
                    wordCounts[i].count = 1;
                    found = 1;
                    break;
                }
            }
            
            // If the word is not found in the array and the array is full
            if (!found && *totalWords < MAX_WORDS) {
                fprintf(stderr, "Word overflow. Max unique words exceeded.\n");
                return;
            }

            token = strtok(NULL, " \n\t");
        }
    }
}

void printWordCounts(WordCount *wordCounts, int totalWords) {
    printf("\nTotal number of words: %d\n", totalWords);
    printf("Word Counts:\n");
    for (int i = 0; i < MAX_WORDS; i++) {
        if (wordCounts[i].word[0] != '\0') {
            printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    WordCount wordCounts[MAX_WORDS] = {0};
    int totalWords = 0;

    countWords(file, wordCounts, &totalWords);
    fclose(file);
    
    printWordCounts(wordCounts, totalWords);

    return 0;
}