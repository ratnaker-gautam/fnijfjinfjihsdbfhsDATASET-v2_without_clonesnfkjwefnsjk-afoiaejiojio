//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_SIZE 1000
#define MAX_SUMMARY_SIZE 500
#define MAX_WORD_SIZE 100
#define MAX_UNIQUE_WORDS 100

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

// Function to convert string to lowercase
void toLowerCase(char *str) {
    for(int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to split input text into words and count their occurrences
int countWords(char *text, WordCount *wordCountArray) {
    char *token;
    int uniqueWords = 0;

    // Tokenize the input text using space and punctuation as delimiters
    token = strtok(text, " ,.-;:!?\"\n");
    while (token != NULL) {
        toLowerCase(token);
        int found = 0;

        // Check if the word is already in the array
        for(int i = 0; i < uniqueWords; i++) {
            if(strcmp(wordCountArray[i].word, token) == 0) {
                wordCountArray[i].count++;
                found = 1;
                break;
            }
        }

        // If not found, add it to the array
        if (!found) {
            strcpy(wordCountArray[uniqueWords].word, token);
            wordCountArray[uniqueWords].count = 1;
            uniqueWords++;
        }

        // Continue tokenizing the string
        token = strtok(NULL, " ,.-;:!?\"\n");
    }
    return uniqueWords;
}

// Comparison function for sorting words by frequency
int compare(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;
    return (wordB->count - wordA->count); // Descending order
}

// Function to generate the summary of the text based on word frequency
void generateSummary(WordCount *wordCountArray, int uniqueWords, char *summary) {
    // Generate summary by joining the most frequent words
    char temp[500] = "";
    int maxWords = 10; // Number of words to include in the summary

    for(int i = 0; i < uniqueWords && i < maxWords; i++) {
        strcat(temp, wordCountArray[i].word);
        strcat(temp, " ");
    }

    // Finalize summary string
    strcpy(summary, temp);
}

// Main function to execute the text summarizer
int main() {
    char text[MAX_TEXT_SIZE];
    WordCount wordCountArray[MAX_UNIQUE_WORDS];
    char summary[MAX_SUMMARY_SIZE];
    
    printf("Enter the text to summarize (max %d characters, end with Ctrl+D):\n", MAX_TEXT_SIZE);
    
    // Read input text
    int totalChars = 0;
    while (fgets(text + totalChars, MAX_TEXT_SIZE - totalChars, stdin)) {
        totalChars += strlen(text + totalChars);
        if (totalChars >= MAX_TEXT_SIZE) break;
    }

    // Count the occurrence of words
    int uniqueWords = countWords(text, wordCountArray);

    // Sort the words by frequency
    qsort(wordCountArray, uniqueWords, sizeof(WordCount), compare);

    // Generate summary
    generateSummary(wordCountArray, uniqueWords, summary);

    // Output summary
    printf("\nSummary of the provided text:\n%s\n", summary);
    
    return 0;
}