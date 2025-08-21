//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_SENTENCE_COUNT 1000

typedef struct {
    char sentence[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

typedef struct {
    Sentence sentences[MAX_SENTENCE_COUNT];
    int count;
} Text;

void add_sentence(Text* text, const char* sentence) {
    if (text->count >= MAX_SENTENCE_COUNT) {
        printf("Error: maximum number of sentences reached.\n");
        return;
    }

    int length = strlen(sentence);
    if (length > MAX_SENTENCE_LENGTH) {
        printf("Warning: sentence truncated to %d characters.\n", MAX_SENTENCE_LENGTH);
        length = MAX_SENTENCE_LENGTH;
    }

    strncpy(text->sentences[text->count].sentence, sentence, length);
    text->sentences[text->count].length = length;
    text->count++;
}

void summarize(Text* text, int max_summary_length) {
    if (text->count == 0) {
        printf("No sentences to summarize.\n");
        return;
    }

    int total_length = 0;
    for (int i = 0; i < text->count; i++) {
        total_length += text->sentences[i].length;
    }

    int summary_length = 0;
    for (int i = 0; i < text->count; i++) {
        summary_length += text->sentences[i].length;
        if (summary_length >= max_summary_length) {
            break;
        }
    }

    printf("Summary: ");
    for (int i = 0; i < summary_length; i++) {
        printf("%c", text->sentences[i].sentence[i]);
    }
    printf("\n");
}

int main() {
    Text text = {0};

    add_sentence(&text, "The quick brown fox jumps over the lazy dog.");
    add_sentence(&text, "The lazy dog yawns and goes back to sleep.");

    summarize(&text, 20);

    return 0;
}