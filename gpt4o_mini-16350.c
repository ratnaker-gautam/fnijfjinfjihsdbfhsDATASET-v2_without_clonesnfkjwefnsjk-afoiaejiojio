//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_SIZE 1024
#define MAX_WORD_SIZE 100
#define MAX_WORD_COUNT 200

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

void initialize_word_count(WordCount *wc, char *word) {
    strcpy(wc->word, word);
    wc->count = 1;
}

int find_word(WordCount wordCounts[], int wordCount, char *word) {
    for (int i = 0; i < wordCount; i++) {
        if (strcmp(wordCounts[i].word, word) == 0) {
            return i;
        }
    }
    return -1; // Not found
}

void process_text(char *text, WordCount wordCounts[], int *wordCount) {
    char *token;
    char delims[] = " ,.-!\n\r\t";
    
    token = strtok(text, delims);
    while (token != NULL) {
        int index = find_word(wordCounts, *wordCount, token);
        if (index != -1) {
            wordCounts[index].count++;
        } else {
            if (*wordCount < MAX_WORD_COUNT) {
                initialize_word_count(&wordCounts[*wordCount], token);
                (*wordCount)++;
            }
        }
        token = strtok(NULL, delims);
    }
}

void sort_word_counts(WordCount wordCounts[], int wordCount) {
    for (int i = 0; i < wordCount - 1; i++) {
        for (int j = i + 1; j < wordCount; j++) {
            if (wordCounts[i].count < wordCounts[j].count) {
                WordCount temp = wordCounts[i];
                wordCounts[i] = wordCounts[j];
                wordCounts[j] = temp;
            }
        }
    }
}

void summarize_text(WordCount wordCounts[], int wordCount) {
    printf("\nWord Frequency Summary:\n");
    printf("------------------------\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    char text[MAX_TEXT_SIZE];
    WordCount wordCounts[MAX_WORD_COUNT];
    int wordCount = 0;

    printf("Enter your text (end with EOF):\n");
    
    // Reading text until EOF
    while (fgets(text, sizeof(text), stdin) != NULL) {
        process_text(text, wordCounts, &wordCount);
    }

    // Sorting word counts in descending order
    sort_word_counts(wordCounts, wordCount);

    // Summarizing text based on word frequency
    summarize_text(wordCounts, wordCount);

    return 0;
}