//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Maximum size for input text and summarized output
#define MAX_TEXT_SIZE 2048
#define MAX_SUMMARY_SIZE 512

// Structure to hold word frequency information
typedef struct {
    char word[50];
    int count;
} WordFrequency;

// Function prototypes
void get_input(char *text);
void preprocess_text(char *text);
int count_words(char *text, WordFrequency *wordFreq);
void sort_word_frequencies(WordFrequency *wordFreq, int totalWords);
void generate_summary(WordFrequency *wordFreq, int totalWords, char *summary);

int main() {
    char text[MAX_TEXT_SIZE];
    char summary[MAX_SUMMARY_SIZE];
    WordFrequency wordFreq[MAX_TEXT_SIZE / 2];
    
    printf("Text Summarizer in C by Ken Thompson's Style\n");
    printf("---------------------------------------------------\n");
    
    get_input(text);
    preprocess_text(text);
    int totalWords = count_words(text, wordFreq);
    
    if (totalWords == 0) {
        printf("No valid words found for summarization.\n");
        return 1;
    }
    
    sort_word_frequencies(wordFreq, totalWords);
    generate_summary(wordFreq, totalWords, summary);
    
    printf("\nGenerated Summary:\n%s\n", summary);
    
    return 0;
}

// Function to get user input
void get_input(char *text) {
    printf("Enter the text (Max %d characters):\n", MAX_TEXT_SIZE);
    fgets(text, MAX_TEXT_SIZE, stdin);
}

// Function to preprocess the input text
void preprocess_text(char *text) {
    for (int i = 0; text[i]; i++) {
        // Convert to lowercase
        text[i] = tolower(text[i]);
        
        // Replace punctuation with spaces
        if (ispunct(text[i])) {
            text[i] = ' ';
        }
    }
}

// Function to count word frequencies
int count_words(char *text, WordFrequency *wordFreq) {
    char *token = strtok(text, " ");
    int totalWords = 0;

    while (token != NULL) {
        int found = 0;
        for (int i = 0; i < totalWords; i++) {
            if (strcmp(wordFreq[i].word, token) == 0) {
                wordFreq[i].count++;
                found = 1;
                break;
            }
        }
        
        if (!found) {
            strcpy(wordFreq[totalWords].word, token);
            wordFreq[totalWords].count = 1;
            totalWords++;
        }
        
        token = strtok(NULL, " ");
    }
    
    return totalWords;
}

// Function to sort word frequencies in descending order
void sort_word_frequencies(WordFrequency *wordFreq, int totalWords) {
    for (int i = 0; i < totalWords - 1; i++) {
        for (int j = i + 1; j < totalWords; j++) {
            if (wordFreq[i].count < wordFreq[j].count) {
                WordFrequency temp = wordFreq[i];
                wordFreq[i] = wordFreq[j];
                wordFreq[j] = temp;
            }
        }
    }
}

// Function to generate a summary based on word frequencies
void generate_summary(WordFrequency *wordFreq, int totalWords, char *summary) {
    summary[0] = '\0'; // Initialize summary with an empty string
    for (int i = 0; i < totalWords && i < 5; i++) { // Summarizing with top 5 frequent words
        char buffer[100];
        sprintf(buffer, "%s(%d) ", wordFreq[i].word, wordFreq[i].count);
        strcat(summary, buffer);
    }
}