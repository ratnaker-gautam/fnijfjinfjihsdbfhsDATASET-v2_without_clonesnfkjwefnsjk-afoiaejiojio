//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_SUMMARY_LENGTH 200
#define MAX_WORDS 100

// Function to extract words from the input text
int extract_words(char *text, char words[][MAX_WORDS]) {
    int count = 0;
    char *token = strtok(text, " ,.-\n");

    while (token != NULL && count < MAX_WORDS) {
        strcpy(words[count], token);
        count++;
        token = strtok(NULL, " ,.-\n");
    }

    return count;
}

// Function to create a summary by taking the first 'n' words
void create_summary(char words[][MAX_WORDS], int word_count, char *summary, int n) {
    summary[0] = '\0'; // Initialize summary string

    for (int i = 0; i < n && i < word_count; i++) {
        strcat(summary, words[i]); // Append word to summary
        if (i < n - 1) {
            strcat(summary, " "); // Add space in between words
        }
    }
}

// Main program to summarize text input
int main() {
    char text[MAX_TEXT_LENGTH];
    char words[MAX_WORDS][MAX_WORDS];
    char summary[MAX_SUMMARY_LENGTH];
    int word_count;

    printf("🎉 Welcome to the Happy C Text Summarizer! 🎉\n");
    printf("Please enter your text (end with Ctrl+D): \n");

    // Reading input text
    size_t len = 0;
    ssize_t read;
    while ((read = getline(&text, &len, stdin)) != -1) {
        // Continue reading until EOF
    }

    // Extract words from text
    word_count = extract_words(text, words);

    // Check for empty input
    if (word_count == 0) {
        printf("😢 The text is empty! Please input some text next time! 😢\n");
        return 1;
    }

    // Create summary using the first 10 words
    int n = 10; // You can change this to summarise with more or less words
    create_summary(words, word_count, summary, n);
    
    // Print the summary
    printf("\n📄 Here is your summary: 📄\n");
    printf("%s\n", summary);
    printf("🎉 Thank you for using the Happy C Text Summarizer! 🎉\n");

    return 0;
}