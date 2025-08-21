//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT 1000
#define MAX_SENTENCES 100
#define MAX_SUMMARY_LENGTH 200

typedef struct {
    char sentences[MAX_SENTENCES][MAX_TEXT];
    int total_sentences;
} Text;

void initialize_text(Text *text) {
    text->total_sentences = 0;
}

void add_sentence(Text *text, const char *sentence) {
    if (text->total_sentences < MAX_SENTENCES) {
        strncpy(text->sentences[text->total_sentences], sentence, MAX_TEXT);
        text->sentences[text->total_sentences][MAX_TEXT - 1] = '\0'; // Ensure null-termination
        text->total_sentences++;
    }
}

void print_sentences(const Text *text) {
    printf("Original Text:\n");
    for (int i = 0; i < text->total_sentences; i++) {
        printf("%d: %s\n", i + 1, text->sentences[i]);
    }
}

int count_words(const char *sentence) {
    int count = 0;
    const char *ptr = sentence;
    while (*ptr) {
        while (*ptr == ' ' || *ptr == '\n') ptr++; // Skip spaces
        if (*ptr == '\0') break; // End of string
        count++;
        while (*ptr != ' ' && *ptr != '\0' && *ptr != '\n') ptr++; // Skip words
    }
    return count;
}

float calculate_score(const char *sentence) {
    int word_count = count_words(sentence);
    float score = (float)word_count / 10.0; // Some arbitrary scoring based on words
    return score;
}

int compare_scores(const void *a, const void *b) {
    return *(float *)b - *(float *)a; // Sort descending based on scores
}

void summarize_text(const Text *text, char *summary) {
    float scores[MAX_SENTENCES];

    for (int i = 0; i < text->total_sentences; i++) {
        scores[i] = calculate_score(text->sentences[i]);
    }

    // Sort the indices based on the scores
    int indices[MAX_SENTENCES];
    for (int i = 0; i < text->total_sentences; i++) indices[i] = i;
    qsort(indices, text->total_sentences, sizeof(int), compare_scores);

    snprintf(summary, MAX_SUMMARY_LENGTH, "Summary:\n");
    for (int i = 0; i < text->total_sentences && i < 3; i++) { // Pick the top 3 scoring sentences
        int idx = indices[i];
        strncat(summary, text->sentences[idx], MAX_TEXT);
        strncat(summary, "\n", 1);
    }
}

int main() {
    Text text;
    initialize_text(&text);

    char input[MAX_TEXT];
    printf("Enter your text below (empty line to finish):\n");

    while (1) {
        fgets(input, MAX_TEXT, stdin);
        if (strcmp(input, "\n") == 0) break;  // Exit on empty line
        add_sentence(&text, input);
    }

    print_sentences(&text);

    char summary[MAX_SUMMARY_LENGTH] = ""; 
    summarize_text(&text, summary);
    
    printf("\n%s", summary);

    return 0;
}