//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void toLowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

int compare(const void *a, const void *b) {
    return ((WordCount *)b)->count - ((WordCount *)a)->count;
}

void processFile(const char *filename, WordCount *wordCounts, int *wordCount) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("File opening failed");
        return;
    }

    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%99s", word) == 1) {
        toLowercase(word);

        int found = 0;
        for (int i = 0; i < *wordCount; i++) {
            if (strcmp(wordCounts[i].word, word) == 0) {
                wordCounts[i].count++;
                found = 1;
                break; 
            }
        }
        
        if (!found && *wordCount < MAX_WORDS) {
            strcpy(wordCounts[*wordCount].word, word);
            wordCounts[*wordCount].count = 1;
            (*wordCount)++;
        }
    }

    fclose(file);
}

void displayResults(WordCount *wordCounts, int wordCount) {
    printf("\nSurprising Word Frequency Analysis Results:\n");
    printf("--------------------------------------------------\n");
    qsort(wordCounts, wordCount, sizeof(WordCount), compare);
    
    for (int i = 0; i < wordCount; i++) {
        printf("Word: '%s' | Count: %d\n", wordCounts[i].word, wordCounts[i].count);
        if (i < 5) {
            printf("Wow! '%s' is quite popular!\n", wordCounts[i].word);
        }
    }
    
    printf("--------------------------------------------------\n");
    printf("The top-eyed words have spoken – again!\n");
}

int main() {
    WordCount wordCounts[MAX_WORDS];
    int wordCount = 0;

    printf("Welcome to the Word Frequency Analyzer!\n");
    printf("Let the counting commence...\n");

    // Process the file and count words
    processFile("input.txt", wordCounts, &wordCount);

    // Display the results in a surprising manner
    displayResults(wordCounts, wordCount);

    printf("Thank you for joining the word adventure!\n");
   
    return 0;
}