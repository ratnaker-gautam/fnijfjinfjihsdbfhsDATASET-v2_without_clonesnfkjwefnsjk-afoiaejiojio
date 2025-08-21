//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100
#define MAX_WORDS 10000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordFrequency;

// Function declarations
void toLowerCase(char *str);
int compare(const void *a, const void *b);
void summarizeText(FILE *file);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    summarizeText(file);
    fclose(file);
    
    return EXIT_SUCCESS;
}

// Convert a string to lower case
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}

// Comparison function for qsort
int compare(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *)a;
    WordFrequency *wordB = (WordFrequency *)b;
    return wordB->count - wordA->count;  // Sort in descending order
}

// Summarize the text and calculate word frequencies
void summarizeText(FILE *file) {
    WordFrequency wordFreq[MAX_WORDS] = {0};
    int wordCount = 0;

    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), file)) {
        char *token = strtok(buffer, " \t\n\r.,!?;:'\"()[]{}<>-");
        while (token != NULL) {
            toLowerCase(token);
            // Check if the word already exists
            int found = 0;
            for (int i = 0; i < wordCount; i++) {
                if (strcmp(wordFreq[i].word, token) == 0) {
                    wordFreq[i].count++;
                    found = 1;
                    break;
                }
            }
            // If not found, add it to the array
            if (!found && wordCount < MAX_WORDS) {
                strcpy(wordFreq[wordCount].word, token);
                wordFreq[wordCount].count = 1;
                wordCount++;
            }
            token = strtok(NULL, " \t\n\r.,!?;:'\"()[]{}<>-");
        }
    }

    // Sort the word frequencies
    qsort(wordFreq, wordCount, sizeof(WordFrequency), compare);

    // Print the summary
    printf("Word Frequency Summary:\n");
    for (int i = 0; i < wordCount && i < 10; i++) {
        printf("%s: %d\n", wordFreq[i].word, wordFreq[i].count);
    }
}