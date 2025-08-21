//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_SIZE 1000
#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

// Structure to hold words and their frequencies.
typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

// Function to convert a string to lowercase.
void toLower(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}

// Function to split text into words and count their frequencies.
int getWordFrequencies(char *text, WordFrequency *wordList) {
    char *token;
    int totalWords = 0;
    char *delim = " ,.!?;:\n";

    token = strtok(text, delim);
    while (token != NULL) {
        toLower(token);
        // Check if word already exists.
        int found = 0;
        for (int i = 0; i < totalWords; i++) {
            if (strcmp(wordList[i].word, token) == 0) {
                wordList[i].frequency++;
                found = 1;
                break;
            }
        }
        // If it's a new word, add it to the list.
        if (!found && totalWords < MAX_WORDS) {
            strcpy(wordList[totalWords].word, token);
            wordList[totalWords].frequency = 1;
            totalWords++;
        }
        token = strtok(NULL, delim);
    }
    return totalWords;
}

// Function to sort words by frequency in descending order.
void sortWordFrequencies(WordFrequency *wordList, int totalWords) {
    for (int i = 0; i < totalWords - 1; i++) {
        for (int j = i + 1; j < totalWords; j++) {
            if (wordList[i].frequency < wordList[j].frequency) {
                WordFrequency temp = wordList[i];
                wordList[i] = wordList[j];
                wordList[j] = temp;
            }
        }
    }
}

// Function to display the most frequent words.
void displayTopWords(WordFrequency *wordList, int totalWords, int topN) {
    printf("\nTop %d words:\n", topN);
    for (int i = 0; i < topN && i < totalWords; i++) {
        printf("%s: %d\n", wordList[i].word, wordList[i].frequency);
    }
}

// Function to summarize the text.
void summarizeText(char *text) {
    WordFrequency wordList[MAX_WORDS];
    int totalWords = getWordFrequencies(text, wordList);
    
    sortWordFrequencies(wordList, totalWords);
    
    displayTopWords(wordList, totalWords, 5);

    printf("\nSummary:\n");
    char *summary = (char*) malloc(sizeof(char) * MAX_TEXT_SIZE);
    summary[0] = '\0';

    for (int i = 0; i < totalWords && strlen(summary) + strlen(wordList[i].word) < MAX_TEXT_SIZE - 10; i++) {
        strcat(summary, wordList[i].word);
        strcat(summary, " ");
    }

    printf("%s\n", summary);
    free(summary);
}

int main() {
    char text[MAX_TEXT_SIZE];
    
    printf("Enter text (max %d characters). Type 'END' to finish input:\n", MAX_TEXT_SIZE);
    size_t len = 0;
    while (1) {
        fgets(text + len, MAX_TEXT_SIZE - len, stdin);
        if (strstr(text + len, "END") != NULL) {
            break;
        }
        len += strlen(text + len);
        if (len >= MAX_TEXT_SIZE - 1) break; // Avoid overflow
    }

    // Remove the 'END' string from the input text.
    char *endPos = strstr(text, "END");
    if (endPos != NULL) {
        *endPos = '\0'; // Null-terminate the string
    }

    summarizeText(text);
    
    return 0;
}