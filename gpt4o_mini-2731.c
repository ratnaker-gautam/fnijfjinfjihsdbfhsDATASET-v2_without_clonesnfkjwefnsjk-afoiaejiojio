//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LEN 1024
#define MAX_SUMMARY_LEN 256
#define MAX_SENTENCE_LEN 256
#define MAX_SENTENCES 10

typedef struct {
    char sentences[MAX_SENTENCES][MAX_SENTENCE_LEN];
    int count;
} Summary;

void clearBuffer() {
    while (getchar() != '\n');
}

void splitIntoSentences(const char* text, Summary* summary) {
    const char* delimiters = ".!?";
    char* text_copy = strdup(text);
    char* token = strtok(text_copy, delimiters);
    
    summary->count = 0;
    
    while (token != NULL && summary->count < MAX_SENTENCES) {
        strncpy(summary->sentences[summary->count], token, MAX_SENTENCE_LEN - 1);
        summary->sentences[summary->count][MAX_SENTENCE_LEN - 1] = '\0'; // Ensure null-termination
        summary->count++;
        token = strtok(NULL, delimiters);
    }
    free(text_copy);
}

int countWords(const char* sentence) {
    char* temp = strdup(sentence);
    int count = 0;
    char* token = strtok(temp, " ");
    
    while (token != NULL) {
        count++;
        token = strtok(NULL, " ");
    }
    
    free(temp);
    return count;
}

int summarizeText(Summary* summary, char* output) {
    int total_words = 0;
    int selected_sentences = 0;

    for (int i = 0; i < summary->count; i++) {
        total_words += countWords(summary->sentences[i]);
    }

    float average_words = (float)total_words / summary->count;
    int word_limit = (int)(average_words * 0.5); // Roughly half of the average words

    output[0] = '\0'; // Initialize output string
    
    for (int i = 0; i < summary->count && selected_sentences < MAX_SENTENCES; i++) {
        if (countWords(summary->sentences[i]) <= word_limit) {
            strcat(output, summary->sentences[i]);
            strcat(output, ". "); // Adding sentence ending
            selected_sentences++;
        }
    }
    return selected_sentences;
}

int main() {
    char text[MAX_TEXT_LEN];
    Summary summary;
    char summarized_output[MAX_SUMMARY_LEN];

    printf("Enter the text to summarize (max %d characters):\n", MAX_TEXT_LEN);
    fgets(text, sizeof(text), stdin);
    
    // Remove newline character, if present
    text[strcspn(text, "\n")] = '\0';
    
    splitIntoSentences(text, &summary);
    
    int count = summarizeText(&summary, summarized_output);
    
    if (count > 0) {
        printf("\nSummarized Output:\n%s\n", summarized_output);
    } else {
        printf("No effective summary could be created.\n");
    }

    clearBuffer(); // To avoid any leftover input issues
    return 0;
}