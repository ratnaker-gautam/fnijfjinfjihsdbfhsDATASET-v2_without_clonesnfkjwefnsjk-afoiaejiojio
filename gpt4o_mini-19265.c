//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_SIZE 1024
#define MAX_SUMMARY_SIZE 128
#define MAX_WORD_SIZE 64
#define MAX_WORDS 200

typedef struct {
    char word[MAX_WORD_SIZE];
    int frequency;
} WordFreq;

// Function to compare two WordFreq structures based on frequency
int compare(const void *a, const void *b) {
    return ((WordFreq *)b)->frequency - ((WordFreq *)a)->frequency;
}

// Function to normalize a word (to lower case and remove punctuation)
void normalize_word(char *word) {
    char *src = word;
    char *dst = word;
    
    while (*src) {
        if (isalpha(*src) || *src == '\'') {
            *dst++ = tolower(*src); // Convert to lowercase
        }
        src++;
    }
    *dst = '\0';
}

// Function to extract text from the user
void input_text(char *text) {
    printf("Enter the text to summarize (end with EOF, Ctrl+D in Linux):\n");
    fgets(text, MAX_TEXT_SIZE, stdin);

    // Removing all lines after the first one if there are more than MAX_TEXT_SIZE
    while (fgets(text + strlen(text), MAX_TEXT_SIZE, stdin) != NULL);
}

// Function to count the frequency of each word
int count_word_frequencies(char *text, WordFreq *wordFreqArray) {
    char *token;
    char buffer[MAX_TEXT_SIZE];
    int word_count = 0;
    
    // Split the text into words using space and punctuation
    strcpy(buffer, text);
    token = strtok(buffer, " \n,.!?;:");

    while (token != NULL) {
        normalize_word(token);
        // Check if the word already exists in the array
        int found = 0;
        for (int i = 0; i < word_count; i++) {
            if (strcmp(wordFreqArray[i].word, token) == 0) {
                wordFreqArray[i].frequency++;
                found = 1;
                break;
            }
        }
        // If it's a new word, add it to the array
        if (!found && word_count < MAX_WORDS) {
            strcpy(wordFreqArray[word_count].word, token);
            wordFreqArray[word_count].frequency = 1;
            word_count++;
        }
        token = strtok(NULL, " \n,.!?;:");
    }
    return word_count;
}

// Function to generate summary based on word frequency
void generate_summary(WordFreq *wordFreqArray, int word_count, char *summary) {
    // Sort the word frequencies in descending order
    qsort(wordFreqArray, word_count, sizeof(WordFreq), compare);

    // Create summary from the top N most frequent words
    int summary_length = 0;
    for (int i = 0; i < word_count && i < 5; i++) {
        summary_length += snprintf(summary + summary_length, MAX_SUMMARY_SIZE - summary_length,
                                    "%s(%d) ", wordFreqArray[i].word, wordFreqArray[i].frequency);
    }
    if (summary_length > 0) summary[summary_length - 1] = '\0';  // Remove last space
}

// Main function
int main() {
    char text[MAX_TEXT_SIZE] = {0};
    WordFreq wordFreqArray[MAX_WORDS] = {0};
    char summary[MAX_SUMMARY_SIZE] = {0};
    
    // Input text from user
    input_text(text);
    
    // Count word frequencies
    int word_count = count_word_frequencies(text, wordFreqArray);
    
    // Generate the summary based on the highest frequency words
    generate_summary(wordFreqArray, word_count, summary);
    
    // Print the original text
    printf("\nOriginal Text:\n%s\n", text);
    
    // Print the summary
    if (summary[0] != '\0') {
        printf("Summary (Top 5 Words): %s\n", summary);
    } else {
        printf("No summary can be generated.\n");
    }
    
    return 0;
}