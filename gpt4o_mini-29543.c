//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 1000
#define MAX_SUMMARY_SIZE 100
#define MAX_WORD_SIZE 20

// Structure to hold a word and its corresponding frequency
typedef struct {
    char word[MAX_WORD_SIZE];
    int frequency;
} WordCount;

// Function prototypes
void toLowerCase(char *str);
void tokenize(char *text, WordCount *wordCounts, int *wordCountSize);
void summarizeText(WordCount *wordCounts, int wordCountSize);

int main() {
    char inputText[MAX_INPUT_SIZE];

    printf("🎉 Welcome to the Cheerful C Text Summarizer! 🎉\n\n");
    printf("Please enter your text (up to %d characters, type 'quit' to exit):\n", MAX_INPUT_SIZE);
    
    while (1) {
        printf("🔍 Enter your text: ");
        fgets(inputText, MAX_INPUT_SIZE, stdin);

        // Handle exit condition
        if (strncmp(inputText, "quit", 4) == 0) {
            printf("🚀 Exiting the Summarizer. Have a great day! 🌈\n");
            break;
        }

        // Initialize the word count array
        WordCount wordCounts[MAX_SUMMARY_SIZE] = {0};
        int wordCountSize = 0;

        // Tokenize and count word frequencies
        tokenize(inputText, wordCounts, &wordCountSize);

        // Summarize the entered text
        printf("\n✨ Here’s the summary of your text! ✨\n");
        summarizeText(wordCounts, wordCountSize);
        printf("\n");
    }
    
    return 0;
}

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to tokenize the text and count word occurrences
void tokenize(char *text, WordCount *wordCounts, int *wordCountSize) {
    char *token = strtok(text, " \n.,!?'\";:-");
    
    while (token != NULL) {
        toLowerCase(token);
        int found = 0;

        // Check if the word is already counted
        for (int i = 0; i < *wordCountSize; i++) {
            if (strcmp(wordCounts[i].word, token) == 0) {
                wordCounts[i].frequency++;
                found = 1;
                break;
            }
        }

        // If not found, add to the list
        if (!found && *wordCountSize < MAX_SUMMARY_SIZE) {
            strcpy(wordCounts[*wordCountSize].word, token);
            wordCounts[*wordCountSize].frequency = 1;
            (*wordCountSize)++;
        }

        token = strtok(NULL, " \n.,!?'\";:-");
    }
}

// Function to summarize the text based on word frequency
void summarizeText(WordCount *wordCounts, int wordCountSize) {
    // Sort the words based on frequency in descending order
    for (int i = 0; i < wordCountSize - 1; i++) {
        for (int j = 0; j < wordCountSize - i - 1; j++) {
            if (wordCounts[j].frequency < wordCounts[j + 1].frequency) {
                // Swap the words
                WordCount temp = wordCounts[j];
                wordCounts[j] = wordCounts[j + 1];
                wordCounts[j + 1] = temp;
            }
        }
    }

    // Display the top 5 words or fewer if there are not enough unique words
    int countToShow = (wordCountSize < 5) ? wordCountSize : 5;
    printf("Here are the top %d words in your text:\n", countToShow);
    
    for (int i = 0; i < countToShow; i++) {
        printf("💬 Word: '%s' - Frequency: %d\n", wordCounts[i].word, wordCounts[i].frequency);
    }
}