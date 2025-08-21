//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_SENTENCE_LENGTH 200
#define MAX_SENTENCES 100

typedef struct {
    char sentences[MAX_SENTENCES][MAX_SENTENCE_LENGTH];
    int count;
} Summary;

// Function prototypes
void read_text(char *text);
void split_into_sentences(const char *text, Summary *summary);
int calculate_sentence_score(const char *sentence, const char *keywords[], int keyword_count);
void summarize_text(Summary *summary, const char *keywords[], int keyword_count);
void print_summary(Summary *summary);

int main() {
    char text[MAX_TEXT_LENGTH];
    const char *keywords[] = {"important", "summary", "key", "information", "main", "crucial"};
    int keyword_count = sizeof(keywords) / sizeof(keywords[0]);

    printf("Enter the text to summarize:\n");
    read_text(text);
    
    Summary summary;
    summary.count = 0;

    split_into_sentences(text, &summary);
    printf("\nOriginal Text:\n%s\n", text);
    
    printf("\nSummary:\n");
    summarize_text(&summary, keywords, keyword_count);
    print_summary(&summary);

    return 0;
}

void read_text(char *text) {
    fgets(text, MAX_TEXT_LENGTH, stdin);
    // Remove trailing newline character
    text[strcspn(text, "\n")] = 0;
}

void split_into_sentences(const char *text, Summary *summary) {
    const char *delimiters = ".!?";
    char *token;
    char *text_copy = strdup(text); // Duplicate to avoid modifying original text
    token = strtok(text_copy, delimiters);

    while (token != NULL) {
        strncpy(summary->sentences[summary->count], token, MAX_SENTENCE_LENGTH - 1);
        summary->sentences[summary->count][MAX_SENTENCE_LENGTH - 1] = '\0'; // Null-terminate
        summary->count++;
        token = strtok(NULL, delimiters);
    }
    
    free(text_copy); // Free the duplicated text
}

int calculate_sentence_score(const char *sentence, const char *keywords[], int keyword_count) {
    int score = 0;
    for (int i = 0; i < keyword_count; i++) {
        if (strstr(sentence, keywords[i]) != NULL) {
            score++;
        }
    }
    return score;
}

void summarize_text(Summary *summary, const char *keywords[], int keyword_count) {
    // Sort sentences by their scores in descending order
    int scores[MAX_SENTENCES];

    for (int i = 0; i < summary->count; i++) {
        scores[i] = calculate_sentence_score(summary->sentences[i], keywords, keyword_count);
    }

    // Simple selection sort to sort sentences based on their score
    for (int i = 0; i < summary->count - 1; i++) {
        for (int j = i + 1; j < summary->count; j++) {
            if (scores[i] < scores[j]) {
                // Swap sentences
                char temp[MAX_SENTENCE_LENGTH];
                strcpy(temp, summary->sentences[i]);
                strcpy(summary->sentences[i], summary->sentences[j]);
                strcpy(summary->sentences[j], temp);
                
                // Swap scores
                int temp_score = scores[i];
                scores[i] = scores[j];
                scores[j] = temp_score;
            }
        }
    }
}

void print_summary(Summary *summary) {
    for (int i = 0; i < summary->count && i < 3; i++) { // Limit to top 3 sentences
        printf("%s.\n", summary->sentences[i]);
    }
}