//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_WORD_LENGTH 100
#define MAX_WORDS 200

// Structure to hold word along with its frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

// Function declarations
void to_lower_case(char *str);
void split_into_words(char *text, WordFrequency *wordList, int *wordCount);
void summarize_text(WordFrequency *wordList, int wordCount);
int compare_frequency(const void *a, const void *b);

int main() {
    char text[MAX_TEXT_LENGTH];

    // Gather input text from the user
    printf("Enter text to summarize (max %d characters, use END to finish input):\n", MAX_TEXT_LENGTH);
    fread(text, sizeof(char), MAX_TEXT_LENGTH - 1, stdin);
    
    // Replace newline characters with a space
    for (int i = 0; i < MAX_TEXT_LENGTH; i++) {
        if (text[i] == '\n') {
            text[i] = ' ';
        }
        if (text[i] == '\0') {
            break;
        }
    }

    // Convert text to lower case
    to_lower_case(text);

    // Prepare to split text into words
    WordFrequency wordList[MAX_WORDS];
    int wordCount = 0;

    // Split text into words and count their occurrences
    split_into_words(text, wordList, &wordCount);

    // Summarize the text based on word frequency
    summarize_text(wordList, wordCount);

    return 0;
}

// Function to convert a string to lower case
void to_lower_case(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to split text into words and count occurrences
void split_into_words(char *text, WordFrequency *wordList, int *wordCount) {
    char *word = strtok(text, " ,.;!?\n");
    while (word != NULL) {
        // Check if the word is already in the wordList
        int found = 0;
        for (int i = 0; i < *wordCount; i++) {
            if (strcmp(wordList[i].word, word) == 0) {
                wordList[i].count++;
                found = 1;
                break;
            }
        }
        // If not found, add to wordList
        if (!found) {
            strcpy(wordList[*wordCount].word, word);
            wordList[*wordCount].count = 1;
            (*wordCount)++;
        }

        // Get the next word
        word = strtok(NULL, " ,.;!?\n");
    }
}

// Function to summarize the text showing the most frequent words
void summarize_text(WordFrequency *wordList, int wordCount) {
    // Sort the wordList by frequency
    qsort(wordList, wordCount, sizeof(WordFrequency), compare_frequency);

    // Display the results
    printf("\nText Summary:\n");
    printf("Most Frequent Words:\n");
    for (int i = 0; i < wordCount && i < 10; i++) { // Display top 10 words
        printf("%s: %d\n", wordList[i].word, wordList[i].count);
    }
}

// Comparison function for sorting
int compare_frequency(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *)a;
    WordFrequency *wordB = (WordFrequency *)b;
    return wordB->count - wordA->count; // Sort in descending order
}