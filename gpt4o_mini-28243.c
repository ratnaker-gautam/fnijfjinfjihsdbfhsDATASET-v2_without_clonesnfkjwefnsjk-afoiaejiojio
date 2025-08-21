//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct WordCount {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

typedef struct TextStats {
    WordCount words[MAX_WORDS];
    int totalWords;
    int uniqueWords;
} TextStats;

// Function to convert a string to lowercase
void toLower(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

// Function to update word count
void updateWordCount(TextStats *stats, const char *word) {
    for (int i = 0; i < stats->uniqueWords; i++) {
        if (strcmp(stats->words[i].word, word) == 0) {
            stats->words[i].count++;
            return;
        }
    }
    // Add new word if not found
    if (stats->uniqueWords < MAX_WORDS) {
        strcpy(stats->words[stats->uniqueWords].word, word);
        stats->words[stats->uniqueWords].count = 1;
        stats->uniqueWords++;
    }
}

// Function to process a line of text
void processLine(TextStats *stats, const char *line) {
    char word[MAX_WORD_LENGTH];
    int pos = 0;

    for (int i = 0; line[i] != '\0'; i++) {
        if (isalpha(line[i])) {
            word[pos++] = line[i];
        } else {
            if (pos > 0) {
                word[pos] = '\0';
                toLower(word);
                updateWordCount(stats, word);
                stats->totalWords++;
                pos = 0;
            }
            // Add handling for non-characters like apostrophes
            if (line[i] == '\'') {
                word[pos++] = line[i];
            }
        }
    }
    // Check for last word in the line
    if (pos > 0) {
        word[pos] = '\0';
        toLower(word);
        updateWordCount(stats, word);
        stats->totalWords++;
    }
}

// Function to print the statistics of the text
void printStats(const TextStats *stats) {
    printf("Total words: %d\n", stats->totalWords);
    printf("Unique words: %d\n", stats->uniqueWords);
    printf("\nWord frequencies:\n");

    for (int i = 0; i < stats->uniqueWords; i++) {
        printf("%s: %d\n", stats->words[i].word, stats->words[i].count);
    }
}

// Main function to read from a file and perform text processing
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Could not open file");
        return EXIT_FAILURE;
    }

    TextStats stats;
    stats.totalWords = 0;
    stats.uniqueWords = 0;

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        processLine(&stats, line);
    }

    fclose(file);
    printStats(&stats);
    
    return EXIT_SUCCESS;
}