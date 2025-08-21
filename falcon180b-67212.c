//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_SENTENCES 1000
#define MIN_SENTENCE_LENGTH 5

typedef struct {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

int main() {
    // Read input text from user
    char inputText[100000];
    printf("Enter the text to summarize: ");
    fgets(inputText, sizeof(inputText), stdin);

    // Remove leading/trailing whitespace
    inputText[strcspn(inputText, "\n")] = '\0';

    // Tokenize input text into sentences
    Sentence sentences[MAX_SENTENCES];
    int numSentences = 0;
    char *token = strtok(inputText, ".");
    while (token!= NULL) {
        if (strlen(token) >= MIN_SENTENCE_LENGTH) {
            strcpy(sentences[numSentences].text, token);
            sentences[numSentences].length = strlen(token);
            numSentences++;
        }
        token = strtok(NULL, ".");
    }

    // Summarize sentences
    int numSummarySentences = 0;
    for (int i = 0; i < numSentences && numSummarySentences < 3; i++) {
        if (sentences[i].length > sentences[numSummarySentences].length) {
            strcpy(sentences[numSummarySentences].text, sentences[i].text);
            sentences[numSummarySentences].length = sentences[i].length;
            numSummarySentences++;
        }
    }

    // Print summary
    printf("Summary:\n");
    for (int i = 0; i < numSummarySentences; i++) {
        printf("%s\n", sentences[i].text);
    }

    return 0;
}