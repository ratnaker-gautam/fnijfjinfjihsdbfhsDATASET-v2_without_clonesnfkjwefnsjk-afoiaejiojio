//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: single-threaded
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

void initializeWordCount(WordCount *wordCounts, int size) {
    for (int i = 0; i < size; i++) {
        wordCounts[i].count = 0;
        memset(wordCounts[i].word, 0, sizeof(wordCounts[i].word));
    }
}

int isDelimiter(char ch) {
    return isspace(ch) || ispunct(ch);
}

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int addWord(WordCount *wordCounts, int *totalWords, const char *word) {
    for (int i = 0; i < *totalWords; i++) {
        if (strcmp(wordCounts[i].word, word) == 0) {
            wordCounts[i].count++;
            return *totalWords; // word found and updated
        }
    }
    // New word found, add it
    strcpy(wordCounts[*totalWords].word, word);
    wordCounts[*totalWords].count = 1;
    (*totalWords)++;
    return *totalWords;
}

void sortWordCounts(WordCount *wordCounts, int totalWords) {
    for (int i = 0; i < totalWords - 1; i++) {
        for (int j = 0; j < totalWords - i - 1; j++) {
            if (wordCounts[j].count < wordCounts[j + 1].count) {
                WordCount temp = wordCounts[j];
                wordCounts[j] = wordCounts[j + 1];
                wordCounts[j + 1] = temp;
            }
        }
    }
}

void printWordCounts(WordCount *wordCounts, int totalWords) {
    printf("\nWord Count Results:\n");
    for (int i = 0; i < totalWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

void countWordsFromFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error: Could not open file %s\n", filename);
        return;
    }
    
    WordCount wordCounts[MAX_WORDS];
    initializeWordCount(wordCounts, MAX_WORDS);

    char buffer[1024];
    int totalWords = 0;

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        char *token = strtok(buffer, " ");
        while (token != NULL) {
            char word[MAX_WORD_LENGTH];
            int index = 0;

            // Remove unwanted characters and convert to lowercase
            for (int i = 0; token[i]; i++) {
                if (!isDelimiter(token[i])) {
                    word[index++] = token[i];
                }
            }
            word[index] = '\0'; // Null-terminate the cleaned word
            
            if (strlen(word) > 0) {
                toLowerCase(word);
                addWord(wordCounts, &totalWords, word);
            }
            token = strtok(NULL, " ");
        }
    }

    sortWordCounts(wordCounts, totalWords);
    printWordCounts(wordCounts, totalWords);
    
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    countWordsFromFile(argv[1]);
    return EXIT_SUCCESS;
}