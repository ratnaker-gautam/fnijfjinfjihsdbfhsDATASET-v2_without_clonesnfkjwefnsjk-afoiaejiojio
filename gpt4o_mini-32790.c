//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LENGTH 1024
#define MAX_SUMMARY_LENGTH 256

// Function to make a string lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to count the frequency of each word
void wordFrequency(char *text, int *frequency, char words[][MAX_LENGTH], int *wordCount) {
    char *token = strtok(text, " ,.-\n");
    while (token != NULL) {
        int found = 0;
        toLowerCase(token);

        for (int i = 0; i < *wordCount; i++) {
            if (strcmp(words[i], token) == 0) {
                frequency[i]++;
                found = 1;
                break;
            }
        }
        
        if (!found) {
            strcpy(words[*wordCount], token);
            frequency[*wordCount] = 1;
            (*wordCount)++;
        }

        token = strtok(NULL, " ,.-\n");
    }
}

// Function to create a romantic summary of the love letter
void createSummary(int *frequency, char words[][MAX_LENGTH], int wordCount, char *summary) {
    snprintf(summary, MAX_SUMMARY_LENGTH, "In the tender whisper of our hearts, ");
    strcat(summary, "we find the echoes of our love expressed through ");
    strcat(summary, "the words that dance like fireflies in the night.\n");

    int count = wordCount < 10 ? wordCount : 10; // Limit to 10 most frequent words

    for (int i = 0; i < count; i++) {
        if (frequency[i] > 1) {
            char buffer[128];
            snprintf(buffer, sizeof(buffer), "My darling, how I adore the word '%s', as it graces our journey %d times.\n", words[i], frequency[i]);
            strcat(summary, buffer);
        }
    }

    strcat(summary, "Let this summary of our feelings linger, as we continue to write our endless love story.");
}

// Main function to run the romantic text summarizer
int main() {
    char inputText[MAX_LENGTH];
    char summary[MAX_SUMMARY_LENGTH];
    char words[100][MAX_LENGTH];
    int frequency[100] = {0};
    int wordCount = 0;
    
    printf("Welcome to the Romantic Text Summarizer!\n");
    printf("Please, pour your heart out in the form of a love letter:\n");

    // Get the love letter input from the user
    fgets(inputText, MAX_LENGTH, stdin);
    
    // Get word frequencies
    wordFrequency(inputText, frequency, words, &wordCount);
    
    // Create a summary based on word frequencies
    createSummary(frequency, words, wordCount, summary);
    
    // Output the romantic summary
    printf("\nHere is your romantic summary:\n");
    printf("%s\n", summary);
    
    return 0;
}