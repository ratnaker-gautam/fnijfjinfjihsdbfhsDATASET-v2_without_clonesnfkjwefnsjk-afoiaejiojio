//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000
#define MAX_SUMMARY_LENGTH 200
#define MAX_SENTENCES 50
#define MAX_WORDS 100

// Structure to represent a sentence
typedef struct {
    char sentence[MAX_LENGTH];
    int score;
} Sentence;

// Function prototypes
void getInput(char *text);
void tokenizeSentences(char *text, Sentence *sentences, int *sentenceCount);
void scoreSentences(Sentence *sentences, int sentenceCount, char *summary);
void createSummary(Sentence *sentences, int sentenceCount, char *summary);

int main() {
    char paragraph[MAX_LENGTH];
    char summary[MAX_SUMMARY_LENGTH];

    printf("Welcome to the C Text Summarizer!\n");
    printf("Please enter a paragraph of text (max %d characters):\n", MAX_LENGTH);
    
    getInput(paragraph);
    
    Sentence sentences[MAX_SENTENCES];
    int sentenceCount = 0;

    tokenizeSentences(paragraph, sentences, &sentenceCount);
    scoreSentences(sentences, sentenceCount, summary);
    createSummary(sentences, sentenceCount, summary);

    printf("\n====================================\n");
    printf("Your summarized text is:\n");
    printf("%s\n", summary);
    printf("====================================\n");

    return 0;
}

// Function to get input from user
void getInput(char *text) {
    fgets(text, MAX_LENGTH, stdin);
    // Remove newline character, if present
    size_t len = strlen(text);
    if (len > 0 && text[len - 1] == '\n') {
        text[len - 1] = '\0';
    }
}

// Function to tokenize input text into sentences
void tokenizeSentences(char *text, Sentence *sentences, int *sentenceCount) {
    char *token = strtok(text, ".!?");
    while (token != NULL && *sentenceCount < MAX_SENTENCES) {
        strcpy(sentences[*sentenceCount].sentence, token);
        sentences[*sentenceCount].score = 0; // Initialize score
        (*sentenceCount)++;
        token = strtok(NULL, ".!?");
    }
}

// Function to score sentences based on keyword presence
void scoreSentences(Sentence *sentences, int sentenceCount, char *summary) {
    char *keyTerms[] = {"important", "noteworthy", "significant", "key", "crucial", "main"};
    int keyTermCount = sizeof(keyTerms) / sizeof(keyTerms[0]);

    for (int i = 0; i < sentenceCount; i++) {
        for (int j = 0; j < keyTermCount; j++) {
            if (strstr(sentences[i].sentence, keyTerms[j]) != NULL) {
                sentences[i].score++;
            }
        }
    }
}

// Function to create a summary from scored sentences
void createSummary(Sentence *sentences, int sentenceCount, char *summary) {
    char temp[MAX_SUMMARY_LENGTH] = "";
    int summaryLength = 0;

    for (int i = 0; i < sentenceCount; i++) {
        // If the sentence score is greater than a threshold, include it in the summary
        if (sentences[i].score > 0 && summaryLength < MAX_SUMMARY_LENGTH) {
            sprintf(temp, "%s. %s", temp, sentences[i].sentence);
            summaryLength = strlen(temp);
            if (summaryLength >= MAX_SUMMARY_LENGTH) {
                break;
            }
        }
    }
    strcpy(summary, temp);
    // Trim leading period if added at the beginning
    if (summary[0] == '.') {
        memmove(summary, summary + 2, strlen(summary) - 1);
    }
}