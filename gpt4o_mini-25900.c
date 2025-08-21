//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_SUMMARY_LENGTH 200
#define MAX_SENTENCE_LENGTH 200
#define MAX_SENTENCES 50

// Struct to hold sentences
typedef struct {
    char sentence[MAX_SENTENCE_LENGTH];
    int score;
} Sentence;

// Function to split the text into sentences
int split_into_sentences(char *text, Sentence *sentences) {
    char *token;
    int count = 0;

    token = strtok(text, ".!?");
    while (token != NULL && count < MAX_SENTENCES) {
        strncpy(sentences[count].sentence, token, MAX_SENTENCE_LENGTH);
        sentences[count].sentence[strcspn(sentences[count].sentence, "\n")] = '\0'; // Strip newline
        sentences[count].score = 0; // Initialize score
        count++;
        token = strtok(NULL, ".!?");
    }
    return count;
}

// Function to simulate scoring a sentence based on some criteria
void score_sentences(Sentence *sentences, int sentence_count, const char *keywords[], int keyword_count) {
    for (int i = 0; i < sentence_count; i++) {
        for (int j = 0; j < keyword_count; j++) {
            if (strstr(sentences[i].sentence, keywords[j]) != NULL) {
                sentences[i].score++;
            }
        }
    }
}

// Function to generate summary based on scores
void generate_summary(Sentence *sentences, int sentence_count, char *summary) {
    int summary_length = 0;
    for (int i = 0; i < sentence_count && summary_length < MAX_SUMMARY_LENGTH; i++) {
        if (sentences[i].score > 0) {
            if (summary_length + strlen(sentences[i].sentence) + 2 < MAX_SUMMARY_LENGTH) {
                strcat(summary, sentences[i].sentence);
                strcat(summary, ". ");
                summary_length += strlen(sentences[i].sentence) + 2;
            }
        }
    }
}

// Function to read text input
void read_input_text(char *text) {
    printf("Enter a block of text (end with EOF):\n");
    size_t length = 0;
    while (getline(&text, &length, stdin) != -1) {
        // Append to the input string
        // We assume the text buffer is large enough
        strcat(text, text);
    }
}

// Main function
int main() {
    char *input_text = (char *)malloc(MAX_TEXT_LENGTH * sizeof(char));
    if (input_text == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        return 1;
    }
    
    // Clear input text
    memset(input_text, 0, MAX_TEXT_LENGTH);

    // Read the input text
    read_input_text(input_text);

    // Prepare for sentence analysis
    Sentence sentences[MAX_SENTENCES];
    int sentence_count = split_into_sentences(input_text, sentences);

    // Define some keywords for scoring
    const char *keywords[] = {"important", "critical", "noteworthy", "significant"};
    int keyword_count = sizeof(keywords) / sizeof(keywords[0]);

    // Score sentences based on keywords
    score_sentences(sentences, sentence_count, keywords, keyword_count);

    // Generate summary
    char summary[MAX_SUMMARY_LENGTH] = "";
    generate_summary(sentences, sentence_count, summary);

    // Output the summary
    printf("\nSummary:\n%s\n", summary);

    // Clean up
    free(input_text);
    return 0;
}