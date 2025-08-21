//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_SENTENCE_LENGTH 200
#define MAX_SENTENCES 50
#define MAX_WORD_LENGTH 20
#define MAX_WORDS 200

typedef struct {
    char sentences[MAX_SENTENCES][MAX_SENTENCE_LENGTH];
    int sentenceCount;
} Text;

void initializeText(Text *text) {
    text->sentenceCount = 0;
}

void addSentence(Text *text, const char *sentence) {
    if (text->sentenceCount < MAX_SENTENCES) {
        strncpy(text->sentences[text->sentenceCount], sentence, MAX_SENTENCE_LENGTH);
        text->sentences[text->sentenceCount][MAX_SENTENCE_LENGTH - 1] = '\0'; // Ensure null termination
        text->sentenceCount++;
    } else {
        printf("Maximum sentence limit reached!\n");
    }
}

int countWords(const char *sentence) {
    int count = 0;
    char temp[MAX_SENTENCE_LENGTH];
    strncpy(temp, sentence, MAX_SENTENCE_LENGTH);
    temp[MAX_SENTENCE_LENGTH - 1] = '\0'; // Ensure null termination
    
    char *token = strtok(temp, " ");
    while (token) {
        count++;
        token = strtok(NULL, " ");
    }
    return count;
}

void summarizeText(Text *text) {
    printf("\n--- Text Summary ---\n");
    for (int i = 0; i < text->sentenceCount; i++) {
        int wordCount = countWords(text->sentences[i]);
        printf("Sentence %d: \"%s\" [Word Count: %d]\n", i + 1, text->sentences[i], wordCount);
    }

    // Identify random sentence for summary sake
    if (text->sentenceCount > 0) {
        printf("\n--- Random Summary Sentence ---\n");
        int randomIndex = rand() % text->sentenceCount;
        printf("Random Summary: \"%s\"\n", text->sentences[randomIndex]);
    }
}

int main() {
    Text text;
    initializeText(&text);

    printf("Enter your text (end with a period '.'): \n");
    char buffer[MAX_TEXT_LENGTH];
    while (fgets(buffer, sizeof(buffer), stdin)) {
        strtok(buffer, "\n"); // Remove newline character
        if (buffer[0] == '.') {
            break; // End input on a single period
        }
        addSentence(&text, buffer);
    }

    summarizeText(&text);

    return 0;
}