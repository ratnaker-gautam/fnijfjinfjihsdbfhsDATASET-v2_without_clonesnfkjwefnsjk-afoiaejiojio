//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1024
#define MAX_SUMMARY_LENGTH 255
#define MAX_SENTENCES 100

// A structure to hold a sentence with its score
typedef struct {
    char sentence[MAX_TEXT_LENGTH];
    int score;
} Sentence;

// Function to calculate the score of each sentence based on a simple algorithm
int calculate_sentence_score(char *sentence) {
    int score = 0;
    char *word = strtok(sentence, " ");
    
    // Trivial scoring: length of the sentence (you may modify this logic)
    while (word != NULL) {
        score += strlen(word);
        word = strtok(NULL, " ");
    }
    
    return score;
}

// Function to summarize the input text
void summarize_text(char *text, char *summary) {
    Sentence sentences[MAX_SENTENCES];
    int sentence_count = 0;
    
    // Split the text into sentences based on periods, exclamation marks and question marks
    char *token = strtok(text, ".!?");
    while (token != NULL && sentence_count < MAX_SENTENCES) {
        strcpy(sentences[sentence_count].sentence, token);
        sentences[sentence_count].score = calculate_sentence_score(sentences[sentence_count].sentence);
        sentence_count++;
        token = strtok(NULL, ".!?");
    }

    // Now we need to select the top scoring sentences
    // Simple algorithm: Sort sentences based on their scores
    for (int i = 0; i < sentence_count - 1; i++) {
        for (int j = 0; j < sentence_count - i - 1; j++) {
            if (sentences[j].score < sentences[j + 1].score) {
                // Swap positions
                Sentence temp = sentences[j];
                sentences[j] = sentences[j + 1];
                sentences[j + 1] = temp;
            }
        }
    }

    // Build the summary from the top N scoring sentences
    snprintf(summary, MAX_SUMMARY_LENGTH, "%s. %s.", sentences[0].sentence, sentences[1].sentence);
}

// Main function to drive the summarizer
int main() {
    char text[MAX_TEXT_LENGTH];
    char summary[MAX_SUMMARY_LENGTH];

    // An imaginative text input by the user
    printf("Enter text to summarize (max %d characters):\n", MAX_TEXT_LENGTH);
    fgets(text, MAX_TEXT_LENGTH, stdin);
    
    // Clean the newline character from input
    text[strcspn(text, "\n")] = 0; 
    
    // Summarize the text
    summarize_text(text, summary);

    // Output the summary
    printf("\nSummary:\n%s\n", summary);

    return 0;
}