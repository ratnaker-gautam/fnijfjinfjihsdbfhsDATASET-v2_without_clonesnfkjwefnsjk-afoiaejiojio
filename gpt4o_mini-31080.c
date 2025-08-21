//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_SENTENCE_LENGTH 200
#define MAX_SENTENCE_COUNT 100

typedef struct {
    char sentences[MAX_SENTENCE_COUNT][MAX_SENTENCE_LENGTH];
    int count;
} Text;

void initializeText(Text *text) {
    text->count = 0;
}

void addSentence(Text *text, const char *sentence) {
    if (text->count < MAX_SENTENCE_COUNT) {
        strncpy(text->sentences[text->count], sentence, MAX_SENTENCE_LENGTH - 1);
        text->sentences[text->count][MAX_SENTENCE_LENGTH - 1] = '\0'; // Safety null-terminate
        text->count++;
    } else {
        fprintf(stderr, "Sentence limit reached!\n");
    }
}

void cleanText(char *line) {
    char *ptr = line;
    while (*ptr) {
        if (*ptr == '\n' || *ptr == '\r') {
            *ptr = '\0'; // Replace newline characters with null terminator
            break;
        }
        ptr++;
    }
}

bool isEndOfSentence(char c) {
    return c == '.' || c == '!' || c == '?';
}

void extractSentences(const char *text, Text *result) {
    char *textCopy = strdup(text);
    char *token = strtok(textCopy, ".!?");
    
    while (token != NULL) {
        cleanText(token);
        addSentence(result, token);
        token = strtok(NULL, ".!?");
    }
    
    free(textCopy);
}

float calculateSentenceWeight(const char *sentence) {
    float weight = 0.0;
    int wordCount = 0;
    const char *delimiters = " \t\n";
    char *token = strtok(strdup(sentence), delimiters); // Duplicate for tokenization
    while (token != NULL) {
        weight += strlen(token) * 0.5; // Assigning some importance based on word length
        wordCount++;
        token = strtok(NULL, delimiters);
    }
    weight += (wordCount > 0) ? (1.0 / wordCount) : 0; // Add a bonus for having words
    return weight;
}

void summarizeText(Text *text, int summaryLength) {
    float weights[MAX_SENTENCE_COUNT];
    for (int i = 0; i < text->count; i++) {
        weights[i] = calculateSentenceWeight(text->sentences[i]);
    }

    // Sort sentences by weight
    for (int i = 0; i < text->count - 1; i++) {
        for (int j = i + 1; j < text->count; j++) {
            if (weights[i] < weights[j]) {
                float tempWeight = weights[i];
                weights[i] = weights[j];
                weights[j] = tempWeight;

                char tempSentence[MAX_SENTENCE_LENGTH];
                strncpy(tempSentence, text->sentences[i], MAX_SENTENCE_LENGTH);
                strncpy(text->sentences[i], text->sentences[j], MAX_SENTENCE_LENGTH);
                strncpy(text->sentences[j], tempSentence, MAX_SENTENCE_LENGTH);
            }
        }
    }

    printf("Summary:\n");
    for (int i = 0; i < summaryLength && i < text->count; i++) {
        printf("%s. ", text->sentences[i]);
    }
    printf("\n");
}

int main() {
    Text text;
    initializeText(&text);
    char input[MAX_TEXT_LENGTH];

    printf("Enter your text (max %d characters). Type 'END' on a new line to finish:\n", MAX_TEXT_LENGTH);
    
    while (1) {
        fgets(input, sizeof(input), stdin);
        if (strncmp(input, "END", 3) == 0) {
            break;
        }
        extractSentences(input, &text);
    }

    int summaryLength;
    printf("How many sentences would you like in the summary? (max %d): ", MAX_SENTENCE_COUNT);
    scanf("%d", &summaryLength);
    
    if (summaryLength <= 0 || summaryLength > MAX_SENTENCE_COUNT) {
        printf("Invalid summary length.\n");
        return 1;
    }

    summarizeText(&text, summaryLength);

    return 0;
}