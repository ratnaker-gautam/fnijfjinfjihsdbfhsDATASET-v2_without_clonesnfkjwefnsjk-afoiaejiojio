//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_SIZE 5000
#define MAX_SENTENCES 100
#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

// Struct to hold a summary sentence
typedef struct {
    char sentence[MAX_TEXT_SIZE];
    int score;
} SentenceScore;

// Function prototypes
void tokenize_input(char *input, char sentences[MAX_SENTENCES][MAX_TEXT_SIZE], int *sentence_count);
void summarize_sentences(char sentences[MAX_SENTENCES][MAX_TEXT_SIZE], int sentence_count, char summary[MAX_TEXT_SIZE]);
int calculate_sentence_score(char *sentence);
void sort_sentences(SentenceScore *scores, int count);
void print_summary(char summary[MAX_TEXT_SIZE], int sentence_count);

int main() {
    char input[MAX_TEXT_SIZE];
    char sentences[MAX_SENTENCES][MAX_TEXT_SIZE];
    char summary[MAX_TEXT_SIZE] = "";
    int sentence_count = 0;

    printf("Enter text to summarize (end with EOF):\n");
    // Read input text
    if (fgets(input, sizeof(input), stdin) == NULL) {
        fprintf(stderr, "Error reading input.\n");
        return 1;
    }

    // Tokenize the input into sentences
    tokenize_input(input, sentences, &sentence_count);

    // Create a summary of the text
    summarize_sentences(sentences, sentence_count, summary);

    // Print the summary
    printf("\nSummary:\n%s\n", summary);

    return 0;
}

// Function to tokenize the input text into sentences
void tokenize_input(char *input, char sentences[MAX_SENTENCES][MAX_TEXT_SIZE], int *sentence_count) {
    char *token = strtok(input, ".!?");
    while (token != NULL && *sentence_count < MAX_SENTENCES) {
        strcpy(sentences[*sentence_count], token);
        (*sentence_count)++;
        token = strtok(NULL, ".!?");
    }
}

// Function to generate a summary from sentences based on their scores
void summarize_sentences(char sentences[MAX_SENTENCES][MAX_TEXT_SIZE], int sentence_count, char summary[MAX_TEXT_SIZE]) {
    SentenceScore scores[MAX_SENTENCES];
    int score_count = 0;

    // Calculate scores for each sentence
    for (int i = 0; i < sentence_count; i++) {
        scores[i].score = calculate_sentence_score(sentences[i]);
        strcpy(scores[i].sentence, sentences[i]);
        score_count++;
    }
    
    // Sort sentences by score
    sort_sentences(scores, score_count);

    // Create summary from top scored sentences
    int summary_length = 0;
    for (int i = 0; i < 3 && i < score_count; i++) { // Taking top 3 sentences
        summary_length += snprintf(summary + summary_length, MAX_TEXT_SIZE - summary_length, "%s. ", scores[i].sentence);
    }
}

// Function to calculate the score of each sentence based on word count and length
int calculate_sentence_score(char *sentence) {
    int score = 0;
    char *word = strtok(sentence, " \n");
    while (word != NULL) {
        score += 1; // Each word gives 1 point
        word = strtok(NULL, " \n");
    }
    return score;
}

// Function to sort sentences based on scores
void sort_sentences(SentenceScore *scores, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (scores[j].score > scores[i].score) {
                SentenceScore temp = scores[i];
                scores[i] = scores[j];
                scores[j] = temp;
            }
        }
    }
}

// Function to print the summary
void print_summary(char summary[MAX_TEXT_SIZE], int sentence_count) {
    printf("%s\n", summary);
}