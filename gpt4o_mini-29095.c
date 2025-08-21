//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 100
#define MAX_WORDS 10000

// Structure to hold frequency of words
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

// Functions declarations
void processTextFile(const char *filename);
void parseLine(char *line, WordCount *wordCount, int *wordCountIndex);
void printWordCounts(WordCount *wordCount, int totalWords);
int compare(const void *a, const void *b);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    processTextFile(argv[1]);
    return EXIT_SUCCESS;
}

void processTextFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    WordCount wordCount[MAX_WORDS] = {0};
    int totalWords = 0;
    char line[MAX_LINE_LENGTH];

    while (fgets(line, sizeof(line), file)) {
        parseLine(line, wordCount, &totalWords);
    }

    fclose(file);
    
    // Sort words by frequency
    qsort(wordCount, totalWords, sizeof(WordCount), compare);
    
    printWordCounts(wordCount, totalWords);
}

void parseLine(char *line, WordCount *wordCount, int *wordCountIndex) {
    char *token = strtok(line, " ,.-!?\n");
    while (token != NULL) {
        // Normalize the token to lower case
        for (char *p = token; *p; ++p) {
            *p = tolower(*p);
        }

        // Check if the word is already counted
        int found = 0;
        for (int i = 0; i < *wordCountIndex; i++) {
            if (strcmp(wordCount[i].word, token) == 0) {
                wordCount[i].count++;
                found = 1;
                break;
            }
        }

        // If the word is new, add it to the wordCount array
        if (!found && *wordCountIndex < MAX_WORDS) {
            strcpy(wordCount[*wordCountIndex].word, token);
            wordCount[*wordCountIndex].count = 1;
            (*wordCountIndex)++;
        }

        token = strtok(NULL, " ,.-!?\n");
    }
}

void printWordCounts(WordCount *wordCount, int totalWords) {
    printf("Word frequency counts:\n");
    for (int i = 0; i < totalWords; i++) {
        if (wordCount[i].count > 0) {
            printf("%s: %d\n", wordCount[i].word, wordCount[i].count);
        }
    }
}

int compare(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;
    return wordB->count - wordA->count; // Sort descending by count
}