//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const int MAX_SENT_LEN = 100; // Max sentence length
const int MAX_SUM_LEN = 25;   // Max summary length

int main() {
    // Get input text from user
    char text[1000];
    printf("Enter the text you want to summarize: ");
    fgets(text, 1000, stdin);

    // Tokenize the text into sentences
    char sentences[100][MAX_SENT_LEN];
    int num_sentences = 0;
    char *ptr = strtok(text, ". ");
    while (ptr != NULL) {
        strcpy(sentences[num_sentences], ptr);
        num_sentences++;
        ptr = strtok(NULL, ". ");
    }

    // Calculate sentence scores
    int scores[100];
    for (int i = 0; i < num_sentences; i++) {
        scores[i] = 0;
        char *word = strtok(sentences[i], " ");
        while (word != NULL) {
            // Give higher score to longer words
            scores[i] += strlen(word);
            word = strtok(NULL, " ");
        }
    }

    // Sort sentences based on scores
    for (int i = 0; i < num_sentences - 1; i++) {
        for (int j = 0; j < num_sentences - i - 1; j++) {
            if (scores[j] < scores[j + 1]) {
                int temp = scores[j];
                scores[j] = scores[j + 1];
                scores[j + 1] = temp;
                char temp_sentence[MAX_SENT_LEN];
                strcpy(temp_sentence, sentences[j]);
                strcpy(sentences[j], sentences[j + 1]);
                strcpy(sentences[j + 1], temp_sentence);
            }
        }
    }

    // Generate summary
    char summary[MAX_SUM_LEN];
    strcpy(summary, "");
    for (int i = 0; i < num_sentences && strlen(summary) < MAX_SUM_LEN; i++) {
        strcat(summary, sentences[i]);
        strcat(summary, ". ");
    }

    // Print the summary
    printf("\nSummary: %s", summary);

    return 0;
}