//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_SUMMARY_LENGTH 300
#define MAX_SENTENCE_LENGTH 256
#define MAX_SENTENCES 50

// Structure to hold a sentence and its score
typedef struct {
    char sentence[MAX_SENTENCE_LENGTH];
    int score;
} Sentence;

// Function to calculate a score for a sentence based on word frequency
void calculate_score(char *text, Sentence *sentences, int sentence_count) {
    char *token;
    int word_count[50] = {0};
    int total_words = 0;

    // Tokenize the text into words
    token = strtok(text, " .;!\n");
    while (token != NULL) {
        total_words++;
        for (int i = 0; i < sentence_count; i++) {
            if (strstr(sentences[i].sentence, token) != NULL) {
                word_count[i]++;
            }
        }
        token = strtok(NULL, " .;!\n");
    }

    // Calculate scores
    for (int i = 0; i < sentence_count; i++) {
        sentences[i].score = (word_count[i] * 100) / total_words; // Just an example scoring method
    }
}

// Function to extract sentences from text
int extract_sentences(char *text, Sentence *sentences) {
    char *token;
    int sentence_count = 0;

    token = strtok(text, ".!?\n");
    while (token != NULL) {
        strncpy(sentences[sentence_count].sentence, token, MAX_SENTENCE_LENGTH);
        sentences[sentence_count].sentence[MAX_SENTENCE_LENGTH - 1] = '\0'; // null-terminate
        sentence_count++;
        token = strtok(NULL, ".!?\n");
    }
    
    return sentence_count;
}

// Function to create the summary
void create_summary(Sentence *sentences, int sentence_count, char *summary) {
    // Simple logic to select top n sentences
    int top_n = 3;
    int selected_count = 0;

    // Sort the sentences based on their score
    for (int i = 0; i < sentence_count; i++) {
        for (int j = i + 1; j < sentence_count; j++) {
            if (sentences[i].score < sentences[j].score) {
                Sentence temp = sentences[i];
                sentences[i] = sentences[j];
                sentences[j] = temp;
            }
        }
    }

    // Build the summary from the top sentences
    for (int i = 0; i < sentence_count && selected_count < top_n; i++) {
        if (sentences[i].score > 0) {
            strncat(summary, sentences[i].sentence, MAX_SUMMARY_LENGTH - strlen(summary) - 1);
            strncat(summary, ". ", MAX_SUMMARY_LENGTH - strlen(summary) - 1);
            selected_count++;
        }
    }
}

// Main function - entry point
int main() {
    char text[MAX_TEXT_LENGTH];
    Sentence sentences[MAX_SENTENCES];
    char summary[MAX_SUMMARY_LENGTH] = "";
    
    printf("Enter the text (max %d characters, EOF to end): \n", MAX_TEXT_LENGTH);
    
    // Read text input from the user
    char ch;
    int i = 0;
    while (i < MAX_TEXT_LENGTH - 1 && (ch = getchar()) != EOF) {
        text[i++] = ch;
    }
    text[i] = '\0'; // Null-terminate the string

    // Extract sentences from text
    int sentence_count = extract_sentences(text, sentences);

    // Calculate the score for each sentence
    calculate_score(text, sentences, sentence_count);

    // Create a summary
    create_summary(sentences, sentence_count, summary);

    // Output the summary
    printf("\nSummary:\n%s\n", summary);

    return 0;
}