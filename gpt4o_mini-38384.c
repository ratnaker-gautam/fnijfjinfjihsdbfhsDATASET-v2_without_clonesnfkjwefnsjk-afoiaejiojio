//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to hold word and its frequency
typedef struct WordFrequency {
    char *word;
    int frequency;
} WordFrequency;

// Function declarations
void processText(const char *text, WordFrequency *wordFreqs, int *wordCount);
void generateSummary(WordFrequency *wordFreqs, int wordCount, int summarySize);
int compare(const void *a, const void *b);
void freeResources(WordFrequency *wordFreqs, int wordCount);

int main() {
    const char *inputText = 
        "In the world of programming, C is a powerful force. It provides a foundation for other languages. "
        "Learning C can lead to a better understanding of how computers work. Many systems and applications "
        "are built using C. ";
    
    WordFrequency *wordFreqs = malloc(100 * sizeof(WordFrequency)); // allocate space for word frequencies
    int wordCount = 0;

    processText(inputText, wordFreqs, &wordCount);
    printf("\nGenerating text summary...\n");
    generateSummary(wordFreqs, wordCount, 5); // summary size is set to 5 words

    freeResources(wordFreqs, wordCount);
    return 0;
}

// Function to process the input text
void processText(const char *text, WordFrequency *wordFreqs, int *wordCount) {
    char *token;
    char *textCopy = strdup(text); // make a copy of input text for tokenization

    token = strtok(textCopy, " ,.!?;\n"); // tokenize the text
    while (token != NULL) {
        int found = 0;
        for (int i = 0; i < *wordCount; i++) {
            if (strcasecmp(wordFreqs[i].word, token) == 0) {
                wordFreqs[i].frequency++;
                found = 1;
                break;
            }
        }
        // If the word was not found, add it
        if (!found) {
            wordFreqs[*wordCount].word = strdup(token);
            wordFreqs[*wordCount].frequency = 1;
            (*wordCount)++;
        }
        token = strtok(NULL, " ,.!?;\n");
    }

    free(textCopy);
}

// Function to generate a summary based on word frequency
void generateSummary(WordFrequency *wordFreqs, int wordCount, int summarySize) {
    // Sort the word frequencies in descending order
    qsort(wordFreqs, wordCount, sizeof(WordFrequency), compare);

    // Display the most frequent words as the summary
    printf("Top %d words in the text:\n", summarySize);
    for (int i = 0; i < summarySize && i < wordCount; i++) {
        printf("%s: %d\n", wordFreqs[i].word, wordFreqs[i].frequency);
    }
}

// Comparison function for qsort
int compare(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *)a;
    WordFrequency *wordB = (WordFrequency *)b;
    return wordB->frequency - wordA->frequency; // descending order
}

// Function to free allocated resources
void freeResources(WordFrequency *wordFreqs, int wordCount) {
    for (int i = 0; i < wordCount; i++) {
        free(wordFreqs[i].word); // free each word
    }
    free(wordFreqs); // free the array itself
}