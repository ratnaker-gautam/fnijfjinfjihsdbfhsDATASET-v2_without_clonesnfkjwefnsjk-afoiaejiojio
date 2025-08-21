//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_SENTENCE_LENGTH 200
#define MAX_SENTENCES 100

typedef struct {
    char text[MAX_TEXT_LENGTH];
    char sentences[MAX_SENTENCES][MAX_SENTENCE_LENGTH];
    int sentenceCount;
} Text;

void initializeText(Text *t) {
    t->sentenceCount = 0;
    memset(t->text, 0, sizeof(t->text));
    for (int i = 0; i < MAX_SENTENCES; i++) {
        memset(t->sentences[i], 0, sizeof(t->sentences[i]));
    }
}

void addText(Text *t, const char *input) {
    strncpy(t->text, input, MAX_TEXT_LENGTH - 1);
}

int splitIntoSentences(Text *t) {
    char *sentence = strtok(t->text, ".!?");
    while (sentence != NULL && t->sentenceCount < MAX_SENTENCES) {
        strncpy(t->sentences[t->sentenceCount++], sentence, MAX_SENTENCE_LENGTH - 1);
        sentence = strtok(NULL, ".!?");
    }
    return t->sentenceCount;
}

void printSentences(const Text *t) {
    printf("Sentences found:\n");
    for (int i = 0; i < t->sentenceCount; i++) {
        printf("%d: %s.\n", i + 1, t->sentences[i]);
    }
}

int countKeywords(const char *sentence, const char *keyword) {
    int count = 0;
    const char *pos = sentence;
    while ((pos = strstr(pos, keyword)) != NULL) {
        count++;
        pos += strlen(keyword);
    }
    return count;
}

void summarizeSentences(Text *t, const char *keyword) {
    printf("\nSummary based on keyword '%s':\n", keyword);
    for (int i = 0; i < t->sentenceCount; i++) {
        if (countKeywords(t->sentences[i], keyword) > 0) {
            printf("%s.\n", t->sentences[i]);
        }
    }
}

int main() {
    Text myText;
    initializeText(&myText);

    printf("Enter text (up to %d characters, end with 'EOF'):\n", MAX_TEXT_LENGTH);
    fflush(stdout);
    fgets(myText.text, MAX_TEXT_LENGTH, stdin);

    // Remove newline character from the input
    myText.text[strcspn(myText.text, "\n")] = 0;

    int numSentences = splitIntoSentences(&myText);
    printSentences(&myText);

    char keyword[MAX_SENTENCE_LENGTH];
    printf("\nEnter a keyword for summarization: ");
    fgets(keyword, MAX_SENTENCE_LENGTH, stdin);
    keyword[strcspn(keyword, "\n")] = 0;

    summarizeSentences(&myText, keyword);

    return 0;
}