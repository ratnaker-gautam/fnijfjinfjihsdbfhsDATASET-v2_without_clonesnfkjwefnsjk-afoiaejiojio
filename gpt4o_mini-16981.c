//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_SIZE 2048
#define MAX_SUMMARY_SIZE 512
#define MAX_SENTENCE_LENGTH 256
#define MAX_SENTENCES 100

typedef struct {
    char sentences[MAX_SENTENCES][MAX_SENTENCE_LENGTH];
    int count;
} SentenceArray;

void toLowerCase(char *str) {
    while (*str) {
        *str = tolower(*str);
        str++;
    }
}

int isEndOfSentence(char c) {
    return (c == '.' || c == '!' || c == '?');
}

void extractSentences(const char *text, SentenceArray *sentences) {
    const char *start = text;
    const char *end;
    sentences->count = 0;

    while (*start) {
        end = start;
        while (*end && !isEndOfSentence(*end)) {
            end++;
        }

        if (end > start) {
            size_t len = end - start;
            if (len < MAX_SENTENCE_LENGTH) {
                strncpy(sentences->sentences[sentences->count], start, len);
                sentences->sentences[sentences->count][len] = '\0'; // Null termination
                sentences->count++;
                if (sentences->count >= MAX_SENTENCES) break; // limit reached
            }
        }

        start = (*end) ? (end + 1) : end; // Move past end, skip delimiter
    }
}

void summarizeText(SentenceArray *sentences, char *summary) {
    if (sentences->count == 0) {
        summary[0] = '\0';
        return;
    }

    size_t totalLength = 0;
    for (int i = 0; i < sentences->count; ++i) {
        totalLength += strlen(sentences->sentences[i]);
    }

    int includedCount = totalLength / 15 <= 5 ? totalLength / 15 : 5;
    summary[0] = '\0';
    for (int i = 0; i < includedCount && i < sentences->count; ++i) {
        strcat(summary, sentences->sentences[i]);
        strcat(summary, " ");
    }
    summary[strcspn(summary, "\n")] = 0; // Remove trailing newline if any
}

int main() {
    char text[MAX_TEXT_SIZE];
    char summary[MAX_SUMMARY_SIZE];
    SentenceArray sentences;

    // A cryptic initial message to user.
    printf("🌀 Enter your prose, a riddle, a lyrical echo... (max 2048 chars):\n");
    fgets(text, sizeof(text), stdin);

    // Convert the text to lowercase
    toLowerCase(text);

    // Extracting sentences from the text.
    extractSentences(text, &sentences);

    // Generating summary based on sentences extracted.
    summarizeText(&sentences, summary);

    // Outputting the cryptic summary back to user.
    printf("\n🔮 The summary wisdom extracted:\n%s\n", summary);

    return 0;
}