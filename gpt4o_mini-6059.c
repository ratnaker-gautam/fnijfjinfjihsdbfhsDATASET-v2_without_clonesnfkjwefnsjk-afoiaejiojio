//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_WORD_LENGTH 50
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void processLine(char *line, WordCount *wordCounts, int *wordCountSize);
void displaySummary(WordCount *wordCounts, int wordCountSize);
int compareWords(const void *a, const void *b);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Could not open file");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    WordCount wordCounts[MAX_WORDS] = {0};
    int wordCountSize = 0;

    while (fgets(line, sizeof(line), file)) {
        processLine(line, wordCounts, &wordCountSize);
    }
    fclose(file);

    qsort(wordCounts, wordCountSize, sizeof(WordCount), compareWords);
    displaySummary(wordCounts, wordCountSize);

    return 0;
}

void processLine(char *line, WordCount *wordCounts, int *wordCountSize) {
    char *token = strtok(line, " ,.-\n");
    while (token != NULL) {
        // Convert to lowercase
        for (char *p = token; *p; ++p) {
            *p = tolower(*p);
        }

        // Check if the word already exists in the list
        int found = 0;
        for (int i = 0; i < *wordCountSize; i++) {
            if (strcmp(wordCounts[i].word, token) == 0) {
                wordCounts[i].count++;
                found = 1;
                break;
            }
        }
        
        // If not found, add to the list
        if (!found && *wordCountSize < MAX_WORDS) {
            strcpy(wordCounts[*wordCountSize].word, token);
            wordCounts[*wordCountSize].count = 1;
            (*wordCountSize)++;
        }

        token = strtok(NULL, " ,.-\n");
    }
}

void displaySummary(WordCount *wordCounts, int wordCountSize) {
    printf("Text Summary:\n");
    printf("=============\n");
    
    // Display top 10 words
    int displayCount = wordCountSize < 10 ? wordCountSize : 10;
    
    for (int i = 0; i < displayCount; i++) {
        printf("Word: '%s' | Count: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
    
    printf("=============\n");
    printf("Total unique words: %d\n", wordCountSize);
}

int compareWords(const void *a, const void *b) {
    WordCount *wordCountA = (WordCount *)a;
    WordCount *wordCountB = (WordCount *)b;

    return wordCountB->count - wordCountA->count; // Descending order
}