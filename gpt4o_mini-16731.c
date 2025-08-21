//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_SIZE 1000
#define MAX_SUMMARY_SIZE 200
#define SENTENCE_DELIMITER '.'
#define WORD_DELIMITER ' '

typedef struct {
    char **sentences;
    int count;
} SentenceArray;

void toLowerCase(char *text) {
    for (int i = 0; text[i]; i++) {
        text[i] = tolower(text[i]);
    }
}

SentenceArray splitIntoSentences(const char *text) {
    SentenceArray sa;
    sa.count = 0;
    sa.sentences = malloc(MAX_TEXT_SIZE * sizeof(char *));
    
    char *textCopy = strdup(text);
    char *sentence = strtok(textCopy, ".");
    
    while (sentence) {
        sa.sentences[sa.count] = strdup(sentence);
        sa.count++;
        sentence = strtok(NULL, ".");
    }
    
    free(textCopy);
    return sa;
}

int wordCount(const char *sentence) {
    int count = 0;
    const char *p = sentence;
    
    while (*p) {
        while (isspace(*p)) p++;
        if (*p) {
            count++;
            while (*p && !isspace(*p)) p++;
        }
    }
    return count;
}

float calculateSentenceScore(const char *sentence) {
    int words = wordCount(sentence);
    float score = 0.0f;
    if (words > 0) {
        score = (float) words;  // Simple scoring: more words = higher score
    }
    return score;
}

void summarizeText(const char *text, char *summary) {
    SentenceArray sa = splitIntoSentences(text);
    
    float *scores = malloc(sa.count * sizeof(float));
    float totalScore = 0.0f;

    for (int i = 0; i < sa.count; i++) {
        scores[i] = calculateSentenceScore(sa.sentences[i]);
        totalScore += scores[i];
    }

    // Best sentences selection
    int summaryCount = 0;
    for (int i = 0; i < sa.count && summaryCount < 5; i++) { // Select top 5 scoring sentences
        if (scores[i] > totalScore / sa.count) {
            strcat(summary, sa.sentences[i]);
            strcat(summary, ".");
            summaryCount++;
        }
    }

    // Free allocated memory
    for (int i = 0; i < sa.count; i++) {
        free(sa.sentences[i]);
    }
    free(sa.sentences);
    free(scores);
}

int main() {
    char text[MAX_TEXT_SIZE];
    char summary[MAX_SUMMARY_SIZE] = "";

    printf("Welcome to the Futuristic Text Summarizer (v1.0)!\n");
    printf("Please enter your text (end with ** to finish input):\n");

    // AI-enabled text input
    while (1) {
        fgets(text, MAX_TEXT_SIZE, stdin);
        if (strncmp(text, "**", 2) == 0) {
            break;
        }
        toLowerCase(text);  // Normalize input
        strcat(summary, text);
    }

    // Summarize the text
    summarizeText(summary, summary);
    
    printf("\nGenerated Summary:\n%s\n", summary);
    return 0;
}