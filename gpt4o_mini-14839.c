//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Maximum number of characters in a sentence
#define MAX_SENTENCE_LENGTH 256
#define MAX_SUMMARY_LENGTH 1024

// Structure to hold a sentence and its corresponding scoring
typedef struct {
    char sentence[MAX_SENTENCE_LENGTH];
    int score;
} SentenceScore;

// Function to calculate the score of each sentence based on word frequency 
int calculate_sentence_score(char *sentence, char **keywords, int keyword_count) {
    int score = 0;
    char *token = strtok(sentence, " .,!?");
    while (token != NULL) {
        for (int i = 0; i < keyword_count; i++) {
            if (strcasecmp(token, keywords[i]) == 0) {
                score++;
            }
        }
        token = strtok(NULL, " .,!?");
    }
    return score;
}

// Function to summarize the text based on scoring of sentences
void summarize_text(char *text, char **keywords, int keyword_count) {
    SentenceScore *sentences = malloc(100 * sizeof(SentenceScore)); // Up to 100 sentences
    int total_sentences = 0;

    char *sentence = strtok(text, ".");
    while (sentence != NULL && total_sentences < 100) {
        strcpy(sentences[total_sentences].sentence, sentence);
        // Calculate the score for the current sentence
        sentences[total_sentences].score = calculate_sentence_score(sentence, keywords, keyword_count);
        total_sentences++;
        sentence = strtok(NULL, ".");
    }

    // Sort sentences based on scores in descending order
    for (int i = 0; i < total_sentences - 1; i++) {
        for (int j = 0; j < total_sentences - i - 1; j++) {
            if (sentences[j].score < sentences[j + 1].score) {
                SentenceScore temp = sentences[j];
                sentences[j] = sentences[j + 1];
                sentences[j + 1] = temp;
            }
        }
    }

    // Create a summary of top-scoring sentences
    char summary[MAX_SUMMARY_LENGTH] = "";
    for (int i = 0; i < total_sentences && i < 5; i++) { // Take top 5 sentences
        strcat(summary, sentences[i].sentence);
        strcat(summary, ". "); // Add a period to separate sentences
    }

    printf("Summary:\n%s\n", summary);

    free(sentences);
}

int main() {
    char *keywords[] = {"important", "significant", "data", "analysis", "process", "result", "finding"};
    int keyword_count = sizeof(keywords) / sizeof(keywords[0]);

    char text[MAX_SUMMARY_LENGTH] = 
        "This is an important finding. The data from the analysis is significant. "
        "Our process yielded remarkable results. It is essential to focus on this analysis. "
        "There are other factors to consider as well. The outcome of this process is noteworthy. "
        "Further studies will enhance our understanding of the findings.";

    summarize_text(text, keywords, keyword_count);

    return 0;
}