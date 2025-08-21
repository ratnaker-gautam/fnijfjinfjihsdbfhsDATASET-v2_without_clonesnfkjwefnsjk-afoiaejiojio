//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT 1000
#define MAX_SUMMARY 200
#define MAX_WORDS 100

// Function Declarations
void get_text(char *text);
void summarize_text(char *text, char *summary);
void tokenize_text(char *text, char **words, int *word_count);
void count_word_frequency(char **words, int word_count, int *frequency);
void generate_summary(char **words, int word_count, int *frequency, char *summary);

int main() {
    char text[MAX_TEXT];
    char summary[MAX_SUMMARY];

    printf("Enter your text (maximum 1000 characters):\n");
    get_text(text);
    
    summarize_text(text, summary);
    
    printf("Summary:\n%s\n", summary);
    
    return 0;
}

// Function to get the text input from the user
void get_text(char *text) {
    fgets(text, MAX_TEXT, stdin);
    // Remove the newline character if present
    size_t len = strlen(text);
    if (len > 0 && text[len - 1] == '\n') {
        text[len - 1] = '\0';
    }
}

// Function to summarize the text
void summarize_text(char *text, char *summary) {
    char *words[MAX_WORDS];
    int word_count = 0;
    int frequency[MAX_WORDS] = {0};

    tokenize_text(text, words, &word_count);
    count_word_frequency(words, word_count, frequency);
    generate_summary(words, word_count, frequency, summary);
}

// Function to tokenize the input text into words
void tokenize_text(char *text, char **words, int *word_count) {
    char *token;
    *word_count = 0;

    token = strtok(text, " ");
    while (token != NULL && *word_count < MAX_WORDS) {
        words[*word_count] = token;
        (*word_count)++;
        token = strtok(NULL, " ");
    }
}

// Function to count the frequency of each word
void count_word_frequency(char **words, int word_count, int *frequency) {
    for (int i = 0; i < word_count; i++) {
        frequency[i] = 1; // Initialize frequency
        for (int j = i + 1; j < word_count; j++) {
            if (strcmp(words[i], words[j]) == 0) {
                frequency[i]++;
                for (int k = j; k < word_count - 1; k++) {
                    words[k] = words[k + 1]; // Remove duplicate
                }
                word_count--;
                j--; // Adjust index after removal
            }
        }
    }
}

// Function to generate a summary based on word frequency
void generate_summary(char **words, int word_count, int *frequency, char *summary) {
    int summary_index = 0;

    for (int i = 0; i < word_count && summary_index < MAX_SUMMARY; i++) {
        // Simple condition to select high-frequency words for summary
        if (frequency[i] > 1) {
            int len = strlen(words[i]);
            if (summary_index + len + 1 < MAX_SUMMARY) { // Space for the word and a space
                if (summary_index > 0) {
                    summary[summary_index++] = ' '; // Add space if not the first word
                }
                strcpy(&summary[summary_index], words[i]);
                summary_index += len;
            }
        }
    }
    summary[summary_index] = '\0'; // Null terminate the summary string
}