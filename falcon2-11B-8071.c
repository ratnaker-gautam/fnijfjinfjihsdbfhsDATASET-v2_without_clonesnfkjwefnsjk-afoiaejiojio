//Falcon2-11B DATASET v1.0 Category: Text Summarizer ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to generate summary of a text
void generate_summary(const char* text, int max_words) {
    // Split the text into sentences
    char** sentences = (char**)malloc(max_words * sizeof(char*));
    int num_sentences = 0;
    char* sentence = strtok(text, " \n\t");
    while (sentence!= NULL) {
        sentences[num_sentences] = sentence;
        num_sentences++;
        sentence = strtok(NULL, " \n\t");
    }

    // Count the frequency of each word in the text
    int** word_counts = (int**)malloc(max_words * sizeof(int*));
    for (int i = 0; i < num_sentences; i++) {
        char* word = strtok(sentences[i], " \n\t");
        while (word!= NULL) {
            if (word_counts[i] == NULL) {
                word_counts[i] = (int*)malloc(strlen(word) * sizeof(int));
            }
            word_counts[i][word - sentences[i]]++;
            word = strtok(NULL, " \n\t");
        }
    }

    // Generate the summary by selecting the most frequent words
    char** summary_words = (char**)malloc(max_words * sizeof(char*));
    int num_summary_words = 0;
    int max_word_count = 0;
    int max_word_index = 0;
    for (int i = 0; i < num_sentences; i++) {
        for (int j = 0; j < strlen(sentences[i]); j++) {
            if (word_counts[i][j] > max_word_count) {
                max_word_count = word_counts[i][j];
                max_word_index = j;
            }
        }
        summary_words[num_summary_words] = sentences[i] + max_word_index;
        num_summary_words++;
    }
    summary_words[num_summary_words] = NULL;

    // Print the summary
    printf("Summary: %s\n", summary_words[0]);
    for (int i = 1; i < num_summary_words; i++) {
        printf(" %s", summary_words[i]);
    }
    printf("\n");

    // Free memory
    for (int i = 0; i < num_sentences; i++) {
        free(sentences[i]);
    }
    free(sentences);
    for (int i = 0; i < num_sentences; i++) {
        free(word_counts[i]);
    }
    free(word_counts);
    free(summary_words);
}

int main() {
    // Example usage
    const char* text = "The quick brown fox jumped over the lazy dog.";
    int max_words = 10;
    generate_summary(text, max_words);
    return 0;
}