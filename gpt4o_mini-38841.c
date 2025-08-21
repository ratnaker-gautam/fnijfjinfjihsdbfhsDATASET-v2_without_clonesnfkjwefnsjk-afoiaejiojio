//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_SUMMARY_LENGTH 200
#define MAX_SENTENCES 100

// Structure to hold a sentence and its corresponding frequency
typedef struct {
    char sentence[MAX_TEXT_LENGTH];
    int frequency;
} SentenceFrequency;

// Function to calculate sentence frequency based on word occurrences
void calculateSentenceFrequency(char *text, SentenceFrequency *sentenceFreq, int *sentenceCount) {
    char *token;
    char *delimiters = ".!?\n";

    // Split the text into sentences
    token = strtok(text, delimiters);
    while (token != NULL) {
        strcpy(sentenceFreq[*sentenceCount].sentence, token);
        sentenceFreq[*sentenceCount].frequency = 0; // Initial frequency
        (*sentenceCount)++;
        token = strtok(NULL, delimiters);
    }
}

// Function to calculate word frequency
void calculateWordFrequency(char *text, int *wordFrequency) {
    char *token;
    char *delimiters = " ,.!?\n";

    token = strtok(text, delimiters);
    while (token != NULL) {
        for (int i = 0; token[i] != '\0'; i++) {
            // Convert to lowercase for uniformity
            token[i] = tolower(token[i]);
        }
        wordFrequency[token[0]]++; // Using ASCII value as index
        token = strtok(NULL, delimiters);
    }
}

// Function to find the most important sentences
void findImportantSentences(SentenceFrequency *sentenceFreq, int sentenceCount,
                             int *wordFrequency, char summary[MAX_SUMMARY_LENGTH]) {
    int maxFrequency = 0;
    char importantSentences[MAX_SENTENCES][MAX_TEXT_LENGTH];
    int impCount = 0;

    for (int i = 0; i < sentenceCount; i++) {
        // Calculate sentence importance based on frequency of words in the sentence
        char *sentence = sentenceFreq[i].sentence;
        int frequencySum = 0;

        char *token = strtok(sentence, " ,.!?\n");
        while (token != NULL) {
            frequencySum += wordFrequency[token[0]]; // Simple frequency count using first char 
            token = strtok(NULL, " ,.!?\n");
        }

        // Store this sentence if it's more important than the current max
        if (frequencySum > maxFrequency) {
            maxFrequency = frequencySum;
            strcpy(importantSentences[0], sentence);
            impCount = 1;
        } else if (frequencySum == maxFrequency && impCount < MAX_SENTENCES) {
            strcpy(importantSentences[impCount++], sentence);
        }
    }

    // Compile the summary
    summary[0] = '\0';
    for (int i = 0; i < impCount; i++) {
        strcat(summary, importantSentences[i]);
        strcat(summary, ". ");  // Add a period after each sentence
    }
}

// Main function to drive the summarization process
int main() {
    char text[MAX_TEXT_LENGTH];
    SentenceFrequency sentenceFreq[MAX_SENTENCES];
    int sentenceCount = 0;
    int wordFrequency[256] = {0}; // For storing word frequency (using ASCII)

    printf("Enter the text to summarize (end input with CTRL+D):\n");

    // Reading text input till EOF
    while (fgets(text, sizeof(text), stdin)) {
        // Remove newline character if present
        text[strcspn(text, "\n")] = 0;
        strcat(text, " "); // Append space to separate inputs
    }

    // Calculate sentence frequency
    calculateSentenceFrequency(text, sentenceFreq, &sentenceCount);
    // Calculate word frequency
    calculateWordFrequency(text, wordFrequency);
    
    char summary[MAX_SUMMARY_LENGTH];
    findImportantSentences(sentenceFreq, sentenceCount, wordFrequency, summary);

    printf("\nGenerated Summary:\n%s\n", summary);
    
    return 0;
}