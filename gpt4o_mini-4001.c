//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_SIZE 1024
#define MAX_SUMMARY_LENGTH 300
#define MAX_WORD_SIZE 50

// Structure to hold word frequency
typedef struct {
    char word[MAX_WORD_SIZE];
    int frequency;
} WordFreq;

// Function to compare two WordFreq structures by frequency
int compare(const void *a, const void *b) {
    WordFreq *wf1 = (WordFreq *)a;
    WordFreq *wf2 = (WordFreq *)b;
    return wf2->frequency - wf1->frequency; // Descending order
}

// Function to count word frequency
int count_words(const char *text, WordFreq *wordFreqArray) {
    char *token;
    char delimiter[] = " ,.!?;:\n";
    int wordCount = 0;

    // Tokenizing the text
    token = strtok((char *) text, delimiter);
    while (token != NULL) {
        int found = 0;
        for (int i = 0; i < wordCount; i++) {
            if (strcmp(wordFreqArray[i].word, token) == 0) {
                wordFreqArray[i].frequency++;
                found = 1;
                break;
            }
        }
        if (!found && wordCount < 100) { // Limit to 100 unique words
            strcpy(wordFreqArray[wordCount].word, token);
            wordFreqArray[wordCount].frequency = 1;
            wordCount++;
        }
        token = strtok(NULL, delimiter);
    }
    return wordCount;
}

// Function to generate a summary from text
void generate_summary(const char *text, char *summary) {
    WordFreq wordFreqArray[100];
    int wordCount = count_words(text, wordFreqArray);
    
    // Sort words by frequency
    qsort(wordFreqArray, wordCount, sizeof(WordFreq), compare);

    // Generating a summary by taking the most frequent words
    summary[0] = '\0'; // Initialize summary as an empty string
    for (int i = 0; i < wordCount && strlen(summary) < MAX_SUMMARY_LENGTH; i++) {
        char buffer[MAX_WORD_SIZE + 5]; // +5 for space and comma
        sprintf(buffer, "%s(%d) ", wordFreqArray[i].word, wordFreqArray[i].frequency);
        if (strlen(summary) + strlen(buffer) < MAX_SUMMARY_LENGTH) {
            strcat(summary, buffer);
        } else {
            break;
        }
    }
}

// Main function
int main() {
    char inputText[MAX_TEXT_SIZE];
    char summary[MAX_SUMMARY_LENGTH];

    printf("Welcome to the Imaginative C Text Summarizer!\n");
    printf("Please enter your text (max %d characters):\n", MAX_TEXT_SIZE - 1);

    // Read input text
    if (fgets(inputText, sizeof(inputText), stdin) == NULL) {
        fprintf(stderr, "Error reading input\n");
        return 1;
    }

    // Generate summary
    generate_summary(inputText, summary);

    // Display summary
    printf("\n--- Summary ---\n");
    printf("%s\n", summary);
    printf("----------------\n");

    return 0;
}