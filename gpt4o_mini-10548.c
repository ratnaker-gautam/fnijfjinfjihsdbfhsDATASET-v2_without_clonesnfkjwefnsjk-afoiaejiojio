//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_SUMMARY_LENGTH 250
#define MAX_SENTENCES 100
#define MAX_WORDS_PER_SENTENCE 50

// Structure to hold sentences and their scores for summarization
typedef struct {
    char text[MAX_TEXT_LENGTH];
    int score;
} Sentence;

// Global variables
Sentence sentences[MAX_SENTENCES];
int sentence_count = 0;

// Function to read the text from a file
void read_text(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file.\n");
        exit(EXIT_FAILURE);
    }

    char buffer[MAX_TEXT_LENGTH];
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        if (sentence_count < MAX_SENTENCES) {
            strcpy(sentences[sentence_count].text, buffer);
            sentences[sentence_count].score = 0; // Initialize score
            sentence_count++;
        }
    }
    fclose(file);
}

// Function to calculate the score of each sentence based on word frequency
void calculate_scores(const char *text) {
    char *words[MAX_WORDS_PER_SENTENCE];
    int word_frequency[100] = {0};
    int total_words = 0;

    // Tokenize input text
    char *token = strtok((char *)text, " .,;:!?\n");
    while (token != NULL) {
        for (int i = 0; i < sentence_count; i++) {
            char *sentence_token = strtok(sentences[i].text, " .,;:!?\n");
            while (sentence_token != NULL) {
                if (strcmp(sentence_token, token) == 0) {
                    sentences[i].score++;
                }
                sentence_token = strtok(NULL, " .,;:!?\n");
            }
        }
        token = strtok(NULL, " .,;:!?\n");
    }
}

// Function to generate a summary of the text
void generate_summary() {
    char summary[MAX_SUMMARY_LENGTH] = "";
    int summary_length = 0;

    for (int i = 0; i < sentence_count; i++) {
        if (sentences[i].score > 0) {
            if (summary_length + strlen(sentences[i].text) < MAX_SUMMARY_LENGTH) {
                strcat(summary, sentences[i].text);
                summary_length += strlen(sentences[i].text);
            }
        }
    }

    printf("Summary:\n%s\n", summary);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Read text from file
    read_text(argv[1]);

    // Join all sentences to create the complete text for scoring
    char complete_text[MAX_TEXT_LENGTH] = "";
    for (int i = 0; i < sentence_count; i++) {
        strcat(complete_text, sentences[i].text);
    }

    // Calculate scores for summarization
    calculate_scores(complete_text);

    // Generate and display the summary
    generate_summary();

    return EXIT_SUCCESS;
}