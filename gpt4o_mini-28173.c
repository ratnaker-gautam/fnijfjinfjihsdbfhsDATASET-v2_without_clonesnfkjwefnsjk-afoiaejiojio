//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to strip punctuation from a word
void stripPunctuation(char *word) {
    char *p = word;
    while (*p) {
        if (ispunct((unsigned char)*p)) {
            *p = '\0';
            break;
        }
        p++;
    }
}

// Struct to hold word information
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

// Function to add or update word count in an array
void addWord(WordCount *words, int *wordCount, const char *newWord) {
    for (int i = 0; i < *wordCount; i++) {
        if (strcmp(words[i].word, newWord) == 0) {
            words[i].count++;
            return;
        }
    }
    strcpy(words[*wordCount].word, newWord);
    words[*wordCount].count = 1;
    (*wordCount)++;
}

// Function to read and process text from a file
void processFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    WordCount words[MAX_WORDS];
    int wordCount = 0;

    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, " \n");
        while (token != NULL) {
            char strippedWord[MAX_WORD_LENGTH];
            strncpy(strippedWord, token, MAX_WORD_LENGTH - 1);
            strippedWord[MAX_WORD_LENGTH - 1] = '\0'; // Ensure null-termination

            toLowerCase(strippedWord);
            stripPunctuation(strippedWord);

            if (strlen(strippedWord) > 0) {
                addWord(words, &wordCount, strippedWord);
            }
            token = strtok(NULL, " \n");
        }
    }
    
    fclose(file);

    // Display the word counts
    printf("Word Counts:\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    processFile(argv[1]);
    return EXIT_SUCCESS;
}