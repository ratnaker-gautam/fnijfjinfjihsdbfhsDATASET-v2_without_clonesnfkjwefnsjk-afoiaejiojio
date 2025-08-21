//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_SENTENCE_LENGTH 100
#define MAX_SENTENCES 100

// Function prototypes
void read_text(char *text);
int split_into_sentences(char *text, char sentences[][MAX_SENTENCE_LENGTH]);
void summarize_sentences(const char sentences[][MAX_SENTENCE_LENGTH], int num_sentences);
void display_summary(char *summary[], int count);

int main() {
    char text[MAX_TEXT_LENGTH];
    char sentences[MAX_SENTENCES][MAX_SENTENCE_LENGTH];
    int num_sentences;

    // Step 1: Read text from user
    printf("Enter your text (end with ^D):\n");
    read_text(text);

    // Step 2: Split text into sentences
    num_sentences = split_into_sentences(text, sentences);
  
    // Step 3: Process and summarize sentences
    summarize_sentences(sentences, num_sentences);
    
    return 0;
}

void read_text(char *text) {
    // Reads text till EOF
    size_t index = 0;
    char c;

    while((c = getchar()) != EOF) {
        if (index < MAX_TEXT_LENGTH - 1) {
            text[index++] = c;
        }
    }
    text[index] = '\0';  // Null terminate the string
}

int split_into_sentences(char *text, char sentences[][MAX_SENTENCE_LENGTH]) {
    int sentence_count = 0;
    char *token = strtok(text, ".!?");

    while (token != NULL && sentence_count < MAX_SENTENCES) {
        strncpy(sentences[sentence_count++], token, MAX_SENTENCE_LENGTH);
        sentences[sentence_count - 1][MAX_SENTENCE_LENGTH - 1] = '\0'; // Ensure null termination
        token = strtok(NULL, ".!?");
    }
    return sentence_count;
}

void summarize_sentences(const char sentences[][MAX_SENTENCE_LENGTH], int num_sentences) {
    char *summary[MAX_SENTENCES];
    int summary_count = 0;

    for (int i = 0; i < num_sentences; i++) {
        // Simple keyword-based summary logic
        if (strstr(sentences[i], "important") || strstr(sentences[i], "key")) {
            summary[summary_count] = malloc(strlen(sentences[i]) + 1);
            strcpy(summary[summary_count], sentences[i]);
            summary_count++;
        } 
    }

    // Display the summarized sentences
    printf("\nSummary:\n");
    display_summary(summary, summary_count);

    // Free allocated memory
    for (int j = 0; j < summary_count; j++) {
        free(summary[j]);
    }
}

void display_summary(char *summary[], int count) {
    if(count == 0) {
        printf("No important sentences found in the text.\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        printf("%d. %s\n", i+1, summary[i]);
    }
}