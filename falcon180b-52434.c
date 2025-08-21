//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 10000

typedef struct {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

typedef struct {
    Sentence sentences[MAX_SENTENCES];
    int numSentences;
} Text;

void addSentence(Text* text, const char* sentence) {
    if (text->numSentences >= MAX_SENTENCES) {
        printf("Error: Too many sentences.\n");
        exit(1);
    }

    Sentence* newSentence = &text->sentences[text->numSentences];
    strncpy(newSentence->text, sentence, MAX_SENTENCE_LENGTH);
    newSentence->length = strlen(sentence);

    text->numSentences++;
}

void summarize(Text* text, double percentage) {
    int totalLength = 0;
    for (int i = 0; i < text->numSentences; i++) {
        totalLength += text->sentences[i].length;
    }

    int summaryLength = (int) (totalLength * percentage / 100.0);
    char* summary = malloc(summaryLength + 1);
    summary[0] = '\0';

    int currentLength = 0;
    for (int i = 0; i < text->numSentences; i++) {
        Sentence* sentence = &text->sentences[i];
        if (currentLength + sentence->length > summaryLength) {
            break;
        }

        strncat(summary, sentence->text, sentence->length);
        currentLength += sentence->length;
    }

    printf("Summary: %s\n", summary);
    free(summary);
}

int main() {
    Text text;
    text.numSentences = 0;

    char input[MAX_SENTENCE_LENGTH];
    while (fgets(input, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        addSentence(&text, input);
    }

    int percentage;
    printf("Enter the desired summary percentage (1-100): ");
    scanf("%d", &percentage);

    summarize(&text, percentage);

    return 0;
}