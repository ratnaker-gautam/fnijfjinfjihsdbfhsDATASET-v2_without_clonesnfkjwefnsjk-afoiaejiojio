//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_SUMMARY_LENGTH 500
#define SUMMARY_RATIO 0.2

// Function to tokenize a sentence
void tokenize(char* sentence, char** tokens) {
    int num_tokens = 0;
    char* token = strtok(sentence, ",.!?;:");
    while (token!= NULL) {
        *(tokens + num_tokens) = token;
        num_tokens++;
        token = strtok(NULL, ",.!?;:");
    }
}

// Function to calculate the frequency of each word in the text
void calculate_word_frequency(char* text, int* word_frequency) {
    char* token;
    int num_tokens = 0;
    int word_count = 0;
    while ((token = strtok(text, ",.!?;:"))!= NULL) {
        if (isalpha(token[0])) {
            num_tokens++;
            word_frequency[word_count++] = 1;
        } else {
            word_frequency[word_count++] = 0;
        }
    }
}

// Function to generate a summary of the text
void generate_summary(char* text, int* word_frequency, char* summary) {
    int num_summary_words = (int) (SUMMARY_RATIO * strlen(text));
    int summary_index = 0;
    int word_index = 0;
    while (summary_index < num_summary_words) {
        if (word_frequency[word_index] > 0) {
            strncat(summary, text + word_index, MAX_SENTENCE_LENGTH);
            summary_index += strlen(text + word_index);
            word_index += strlen(text + word_index);
        } else {
            word_index++;
        }
    }
    summary[summary_index] = '\0';
}

int main() {
    char input_text[MAX_SENTENCE_LENGTH];
    char* tokens[MAX_SENTENCE_LENGTH];
    int word_frequency[MAX_SENTENCE_LENGTH];
    char summary[MAX_SUMMARY_LENGTH];

    printf("Enter a text to summarize:");
    fgets(input_text, MAX_SENTENCE_LENGTH, stdin);

    // Tokenize input text
    tokenize(input_text, tokens);

    // Calculate word frequency
    calculate_word_frequency(input_text, word_frequency);

    // Generate summary
    generate_summary(input_text, word_frequency, summary);

    printf("Summary:\n%s\n", summary);

    return 0;
}