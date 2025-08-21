//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILENAME_LENGTH 100
#define MAX_WORD_LENGTH 50
#define MAX_WORDS_IN_FILE 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void trim_newline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

int add_word(WordCount *wordCounts, int currentCount, const char *word) {
    for (int i = 0; i < currentCount; i++) {
        if (strcmp(wordCounts[i].word, word) == 0) {
            wordCounts[i].count++;
            return currentCount; // Return the unchanged count
        }
    }
    // If the word is not found, add it to the array
    strcpy(wordCounts[currentCount].word, word);
    wordCounts[currentCount].count = 1;
    return currentCount + 1; // Increment the count
}

void print_word_counts(WordCount *wordCounts, int count) {
    printf("\nWord Count Summary:\n");
    for (int i = 0; i < count; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

void process_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Couldn't open file %s\n", filename);
        return;
    }

    WordCount wordCounts[MAX_WORDS_IN_FILE];
    int totalWords = 0;
    char line[256];

    while (fgets(line, sizeof(line), file)) {
        trim_newline(line);
        char *word = strtok(line, " ");
        while (word != NULL) {
            totalWords = add_word(wordCounts, totalWords, word);
            word = strtok(NULL, " ");
        }
    }

    fclose(file);
    print_word_counts(wordCounts, totalWords);
}

int main() {
    char filename[MAX_FILENAME_LENGTH];

    printf("Welcome to the C Word Count Tool!\n");
    printf("Please enter the filename you want to analyze: ");
    fgets(filename, sizeof(filename), stdin);
    trim_newline(filename);
    
    process_file(filename);
    
    printf("\nThank you for using the Word Count Tool. Goodbye!\n");
    return 0;
}