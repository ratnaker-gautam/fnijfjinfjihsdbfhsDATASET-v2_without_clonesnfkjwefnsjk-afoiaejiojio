//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_SIZE 1000
#define MAX_WORD_SIZE 100
#define MAX_WORDS 200

typedef struct {
    char *word;
    int count;
} WordCount;

// Function declarations
void readText(char *text);
int tokenizeWords(char *text, char words[MAX_WORDS][MAX_WORD_SIZE]);
int wordFrequency(char words[MAX_WORDS][MAX_WORD_SIZE], int num_words, WordCount *word_counts);
void printSummary(WordCount *word_counts, int unique_words);
void freeMemory(WordCount *word_counts, int unique_words);

int main() {
    char text[MAX_TEXT_SIZE];
    char words[MAX_WORDS][MAX_WORD_SIZE];
    int unique_word_count;
    
    printf("Welcome to the C Text Summarizer!\n");
    
    // Step 1: Read the text input
    printf("Please enter the text you want to summarize (end with a line containing only '.' character):\n");
    readText(text);

    // Step 2: Tokenize the words from the text
    unique_word_count = tokenizeWords(text, words);
    
    // Step 3: Count the frequency of each word
    WordCount *word_counts = (WordCount*)malloc(unique_word_count * sizeof(WordCount));
    if (word_counts == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        return 1;
    }
    
    unique_word_count = wordFrequency(words, unique_word_count, word_counts);

    // Step 4: Print the summary of word frequencies
    printSummary(word_counts, unique_word_count);

    // Step 5: Free allocated memory
    freeMemory(word_counts, unique_word_count);

    printf("Thank you for using the C Text Summarizer!\n");
    return 0;
}

void readText(char *text) {
    char buffer[MAX_TEXT_SIZE];
    text[0] = '\0'; // Initialize text

    while (fgets(buffer, sizeof(buffer), stdin)) {
        if (strcmp(buffer, ".\n") == 0) {
            break; // End input on single '.'
        }
        strcat(text, buffer); // Append to text
    }
}

int tokenizeWords(char *text, char words[MAX_WORDS][MAX_WORD_SIZE]) {
    int num_words = 0;
    char *token;

    token = strtok(text, " \n,.!?;:");
    while (token != NULL && num_words < MAX_WORDS) {
        strncpy(words[num_words], token, MAX_WORD_SIZE - 1);
        words[num_words][MAX_WORD_SIZE - 1] = '\0'; // Null terminate to avoid overflow
        num_words++;
        token = strtok(NULL, " \n,.!?;:");
    }
    return num_words;
}

int wordFrequency(char words[MAX_WORDS][MAX_WORD_SIZE], int num_words, WordCount *word_counts) {
    int unique_count = 0;

    for (int i = 0; i < num_words; i++) {
        int found = 0;

        for (int j = 0; j < unique_count; j++) {
            if (strcmp(word_counts[j].word, words[i]) == 0) {
                word_counts[j].count++;
                found = 1;
                break;
            }
        }

        // If the word was not found in unique list, add it
        if (!found) {
            word_counts[unique_count].word = strdup(words[i]); // Duplicate the string
            word_counts[unique_count].count = 1;
            unique_count++;
        }
    }
    return unique_count;
}

void printSummary(WordCount *word_counts, int unique_words) {
    printf("\nSummary of word frequencies:\n");
    for (int i = 0; i < unique_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

void freeMemory(WordCount *word_counts, int unique_words) {
    for (int i = 0; i < unique_words; i++) {
        free(word_counts[i].word); // Free each duplicated string
    }
    free(word_counts); // Free the main array
}