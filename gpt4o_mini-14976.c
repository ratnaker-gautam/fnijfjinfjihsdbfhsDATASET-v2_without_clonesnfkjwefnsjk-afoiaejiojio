//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_SUMMARY_LENGTH 200
#define MAX_SENTENCES 100
#define TRUE 1
#define FALSE 0

typedef struct {
    char* sentence;
    int score;
} SentenceScore;

// Function to split text into sentences
int splitSentences(const char* text, char sentences[MAX_SENTENCES][MAX_TEXT_LENGTH]) {
    int sentenceCount = 0;
    const char* p = text;
    const char* start = text;

    while (*p) {
        if (*p == '.' || *p == '?' || *p == '!') {
            int length = p - start + 1; // Include punctuation
            strncpy(sentences[sentenceCount], start, length);
            sentences[sentenceCount][length] = '\0'; // Null-terminate
            sentenceCount++;
            start = p + 1; // Move past punctuation
        }
        p++;
    }
    
    // Catch any sentence at the end without proper punctuation
    if (start < p) {
        strcpy(sentences[sentenceCount], start);
        sentenceCount++;
    }

    return sentenceCount;
}

// Functio to score each sentence based on keyword frequency
void scoreSentences(char sentences[MAX_SENTENCES][MAX_TEXT_LENGTH], int sentenceCount, const char* keywords[], int keywordCount, SentenceScore scoredSentences[MAX_SENTENCES]) {
    for (int i = 0; i < sentenceCount; i++) {
        scoredSentences[i].sentence = strdup(sentences[i]);
        scoredSentences[i].score = 0;

        for (int j = 0; j < keywordCount; j++) {
            char* found = strstr(scoredSentences[i].sentence, keywords[j]);
            while (found != NULL) {
                scoredSentences[i].score++;
                found = strstr(found + 1, keywords[j]); // Increment pointer to find next occurrence
            }
        }
    }
}

// Function to sort sentences by score
int compare(const void* a, const void* b) {
    return ((SentenceScore*)b)->score - ((SentenceScore*)a)->score; // Higher score first
}

// Function to generate the summary
void generateSummary(SentenceScore scoredSentences[MAX_SENTENCES], int sentenceCount, char* summary) {
    char *ptr = summary;
    for (int i = 0; i < sentenceCount; i++) {
        if (i > 0) {
            ptr += sprintf(ptr, " "); // Add a space before appending next sentence
        }
        ptr += sprintf(ptr, "%s", scoredSentences[i].sentence);
        if (ptr - summary >= MAX_SUMMARY_LENGTH) {
            break; // Limit summary length
        }
    }
    *ptr = '\0'; // Null terminate the summary
}

// Main function
int main() {
    char text[MAX_TEXT_LENGTH];
    char sentences[MAX_SENTENCES][MAX_TEXT_LENGTH] = {0};
    SentenceScore scoredSentences[MAX_SENTENCES];
    char* keywords[] = {"important", "summary", "information", "text", "analysis"};

    printf("Enter the text to summarize (max %d characters, end with a blank line):\n", MAX_TEXT_LENGTH);
    
    // Read multi-line input
    char line[256];
    while (TRUE) {
        fgets(line, sizeof(line), stdin);
        if (strcmp(line, "\n") == 0) break;
        strncat(text, line, MAX_TEXT_LENGTH - strlen(text) - 1);
    }

    // Process the text
    int sentenceCount = splitSentences(text, sentences);
    scoreSentences(sentences, sentenceCount, keywords, sizeof(keywords) / sizeof(keywords[0]), scoredSentences);

    // Sort sentences by score
    qsort(scoredSentences, sentenceCount, sizeof(SentenceScore), compare);

    // Generate a summary with the highest scored sentences
    char summary[MAX_SUMMARY_LENGTH] = {0};
    generateSummary(scoredSentences, sentenceCount, summary);

    printf("\nGenerated Summary:\n%s\n", summary);

    // Free allocated memory
    for (int i = 0; i < sentenceCount; i++) {
        free(scoredSentences[i].sentence);
    }

    return 0;
}