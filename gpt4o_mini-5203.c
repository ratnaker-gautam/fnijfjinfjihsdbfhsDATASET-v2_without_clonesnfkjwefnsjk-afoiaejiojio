//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_LENGTH 1024
#define MAX_SENTENCE_LENGTH 256
#define MAX_SUMMARY_LENGTH 512
#define MAX_WORDS 100

// Function to determine if a character is an end-of-sentence punctuation
int is_end_of_sentence(char c) {
    return c == '.' || c == '!' || c == '?';
}

// Function to convert a string to lowercase
void to_lowercase(char* str) {
    for (int i = 0; str[i]; i++)
        str[i] = tolower(str[i]);
}

// Function to split text into sentences
void split_into_sentences(const char* text, char sentences[][MAX_SENTENCE_LENGTH], int* sentence_count) {
    int i = 0, j = 0, k = 0;
    while (text[i] != '\0' && *sentence_count < MAX_WORDS) {
        if (is_end_of_sentence(text[i])) {
            sentences[*sentence_count][j] = '\0'; // End the current sentence
            (*sentence_count)++;
            j = 0; // Reset sentence index
            i++; // Move past punctuation
        } else {
            if (text[i] != ' ') {
                sentences[*sentence_count][j++] = text[i]; // Add char to current sentence
            }
            i++;
        }
    }
    sentences[*sentence_count][j] = '\0'; // Make sure the last sentence is null-terminated
}

// Function to summarize the text
void summarize_text(char sentences[][MAX_SENTENCE_LENGTH], int sentence_count, char* summary) {
    int summary_length = 0;

    // Simple algorithm: choose every alternate sentence
    for (int i = 0; i < sentence_count; i += 2) {
        if (summary_length + strlen(sentences[i]) < MAX_SUMMARY_LENGTH) {
            strcat(summary, sentences[i]);
            strcat(summary, " "); // Add space after each sentence
            summary_length += strlen(sentences[i]) + 1; // Update length
        }
    }
}

int main() {
    char input_text[MAX_TEXT_LENGTH];
    char sentences[MAX_WORDS][MAX_SENTENCE_LENGTH];
    char summary[MAX_SUMMARY_LENGTH] = "";
    int sentence_count = 0;

    printf("Welcome to the Retro C Text Summarizer!\n");
    printf("Please enter your text (max %d characters):\n", MAX_TEXT_LENGTH);
    
    // Get input text
    fgets(input_text, MAX_TEXT_LENGTH, stdin);
    to_lowercase(input_text); // convert input text to lowercase for easier processing

    // Split the input text into sentences
    split_into_sentences(input_text, sentences, &sentence_count);
    
    // Generate summary from the sentences
    summarize_text(sentences, sentence_count, summary);

    // Display the original input and the summary
    printf("\nOriginal Text:\n%s\n", input_text);
    printf("Generated Summary:\n%s\n", summary);

    return 0;
}