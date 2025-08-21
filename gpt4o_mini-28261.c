//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_SUMMARY_LENGTH 200

// Function Declarations
void getInputText(char *text);
void countSentencesAndWords(const char *text, int *sentence_count, int *word_count);
void summarizeText(const char *text, char *summary, int summary_length);
void printSummary(const char *summary);

// Main function
int main() {
    char text[MAX_TEXT_LENGTH];
    char summary[MAX_SUMMARY_LENGTH];

    getInputText(text);
    int sentence_count = 0, word_count = 0;

    countSentencesAndWords(text, &sentence_count, &word_count);
    printf("Total Sentences: %d\nTotal Words: %d\n", sentence_count, word_count);

    summarizeText(text, summary, MAX_SUMMARY_LENGTH);
    printSummary(summary);

    return 0;
}

// Function to get input text from user
void getInputText(char *text) {
    printf("Enter the text to be summarized (max %d characters):\n", MAX_TEXT_LENGTH);
    fgets(text, MAX_TEXT_LENGTH, stdin);
}

// Function to count the number of sentences and words in the text
void countSentencesAndWords(const char *text, int *sentence_count, int *word_count) {
    const char *ptr = text;
    while (*ptr) {
        if (*ptr == '.' || *ptr == '!' || *ptr == '?') {
            (*sentence_count)++;
        }
        if (*ptr == ' ' || *ptr == '\n' || *ptr == '\t') {
            (*word_count)++;
        }
        ptr++;
    }
    // Adding one to word count for the last word if not followed by space
    if (ptr != text) {
        (*word_count)++;
    }
}

// Function to create a simple summary from the text
void summarizeText(const char *text, char *summary, int summary_length) {
    const char *end_of_sentence = NULL;
    int word_count = 0;
    const char *ptr = text;
    int added_chars = 0;

    while (*ptr && added_chars < summary_length - 1) {
        end_of_sentence = ptr;

        // Move to the next sentence
        while (*end_of_sentence && *end_of_sentence != '.' && *end_of_sentence != '!' && *end_of_sentence != '?') {
            end_of_sentence++;
        }

        // Copy the sentence to the summary
        if (end_of_sentence != ptr) {
            int sentence_length = end_of_sentence - ptr + 1; // include punctuation
            if (added_chars + sentence_length < summary_length) {
                strncpy(summary + added_chars, ptr, sentence_length);
                added_chars += sentence_length;
                summary[added_chars] = '\0'; // null-terminate

                // Count number of words in the summarized part
                while (ptr < end_of_sentence) {
                    if (*ptr == ' ' || *ptr == '\n' || *ptr == '\t') {
                        word_count++;
                    }
                    ptr++;
                }
                word_count++; // for the last word in the sentence
            }
        }

        // Move past the punctuation
        ptr++; 
    }

    printf("Summary contains %d words.\n", word_count);
}

// Function to print the summary
void printSummary(const char *summary) {
    printf("\nSummary:\n%s\n", summary);
}