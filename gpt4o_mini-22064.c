//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 10000
#define MAX_SENTENCE_LENGTH 500
#define MAX_SENTENCES 200

// Function to split text into sentences
int split_into_sentences(char *text, char sentences[MAX_SENTENCES][MAX_SENTENCE_LENGTH]) {
    int count = 0;
    char *token;

    token = strtok(text, ".!?");
    while (token != NULL && count < MAX_SENTENCES) {
        strncpy(sentences[count], token, MAX_SENTENCE_LENGTH);
        sentences[count][MAX_SENTENCE_LENGTH - 1] = '\0'; // Ensure null termination
        count++;
        token = strtok(NULL, ".!?");
    }
    return count;
}

// Function to count the number of words in a sentence
int count_words(char *sentence) {
    int count = 0;
    char *token = strtok(sentence, " \n");

    while (token != NULL) {
        count++;
        token = strtok(NULL, " \n");
    }
    return count;
}

// Simple function to generate a summary based on sentence lengths
void summarize_text(char sentences[MAX_SENTENCES][MAX_SENTENCE_LENGTH], int sentence_count, int max_summary_sentences) {
    int word_counts[MAX_SENTENCES];
    int i;

    // Calculate word count for each sentence
    for (i = 0; i < sentence_count; i++) {
        char sentence_copy[MAX_SENTENCE_LENGTH];
        strncpy(sentence_copy, sentences[i], MAX_SENTENCE_LENGTH);
        word_counts[i] = count_words(sentence_copy);
    }

    // Sort sentences based on word count (simple bubble sort for demo purposes)
    for (i = 0; i < sentence_count - 1; i++) {
        for (int j = 0; j < sentence_count - i - 1; j++) {
            if (word_counts[j] < word_counts[j + 1]) {
                // Swap word counts
                int temp_count = word_counts[j];
                word_counts[j] = word_counts[j + 1];
                word_counts[j + 1] = temp_count;

                // Swap sentences
                char temp_sentence[MAX_SENTENCE_LENGTH];
                strncpy(temp_sentence, sentences[j], MAX_SENTENCE_LENGTH);
                strncpy(sentences[j], sentences[j + 1], MAX_SENTENCE_LENGTH);
                strncpy(sentences[j + 1], temp_sentence, MAX_SENTENCE_LENGTH);
            }
        }
    }

    // Print top sentences for summary
    printf("Summary:\n");
    for (i = 0; i < max_summary_sentences && i < sentence_count; i++) {
        printf("%s.\n", sentences[i]);
    }
}

// Main function
int main() {
    char text[MAX_TEXT_LENGTH];
    char sentences[MAX_SENTENCES][MAX_SENTENCE_LENGTH];
    
    printf("Enter the text to summarize (max %d characters):\n", MAX_TEXT_LENGTH);
    fgets(text, MAX_TEXT_LENGTH, stdin);

    // Split text into sentences
    int sentence_count = split_into_sentences(text, sentences);

    // Get the number of summary sentences from the user
    int max_summary_sentences = 3;
    printf("Enter the maximum number of summary sentences (default is %d): ", max_summary_sentences);
    char input[10];
    fgets(input, sizeof(input), stdin);
    if (strlen(input) > 1) {
        max_summary_sentences = atoi(input);
    }

    // Generate summary
    summarize_text(sentences, sentence_count, max_summary_sentences);

    return 0;
}