//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_SIZE 1000
#define MAX_SENTENCE_SIZE 200
#define MAX_SUMMARIES 5

// Function to check if a character is a sentence-ending punctuation
int is_end_punctuation(char c) {
    return c == '.' || c == '!' || c == '?';
}

// Function to split text into sentences
int split_into_sentences(char *text, char sentences[MAX_SUMMARIES][MAX_SENTENCE_SIZE]) {
    int sentence_count = 0;
    char *sentence_start = text;
    
    while (*sentence_start && sentence_count < MAX_SUMMARIES) {
        char *sentence_end = sentence_start;
        while (*sentence_end && !is_end_punctuation(*sentence_end)) {
            sentence_end++;
        }

        // If we've reached an end punctuation mark, we can store the sentence
        if (*sentence_end) {
            strncpy(sentences[sentence_count], sentence_start, sentence_end - sentence_start + 1);
            sentences[sentence_count][sentence_end - sentence_start + 1] = '\0'; // Null-terminate the string
            sentence_count++;
            sentence_start = sentence_end + 1; // Move to the next sentence
        } else {
            break; // End of text
        }
    }

    return sentence_count;
}

// Cheerful function to print the summarized sentences
void print_summary(char sentences[MAX_SUMMARIES][MAX_SENTENCE_SIZE], int count) {
    printf("🎉 Here are the summarized sentences for you! 🎉\n");
    for (int i = 0; i < count; i++) {
        printf("%d: %s\n", i + 1, sentences[i]);
    }
}

int main() {
    char text[MAX_TEXT_SIZE];
    char sentences[MAX_SUMMARIES][MAX_SENTENCE_SIZE];
    int sentence_count;

    printf("✨ Welcome to the C Text Summarizer! ✨\n");
    printf("Please enter your text (up to %d characters):\n", MAX_TEXT_SIZE);
    
    // Get user input
    fgets(text, MAX_TEXT_SIZE, stdin);
    
    // Remove newline character if it exists
    text[strcspn(text, "\n")] = 0;

    printf("\n🌟 Sweet! You've entered: 🌟\n%s\n", text);
    
    // Split the text into sentences
    sentence_count = split_into_sentences(text, sentences);

    // Check if we have any sentences to display
    if (sentence_count > 0) {
        print_summary(sentences, sentence_count);
    } else {
        printf("😢 Oops! It seems there are no complete sentences to summarize. Please try again!\n");
    }

    printf("\n🎈 Thank you for using the C Text Summarizer! 🎈\n");
    return 0;
}