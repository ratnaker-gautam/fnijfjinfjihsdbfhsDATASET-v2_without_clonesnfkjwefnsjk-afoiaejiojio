//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_SENTENCE_COUNT 1000

typedef struct {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

typedef struct {
    Sentence sentences[MAX_SENTENCE_COUNT];
    int count;
} Document;

void addSentence(Document* doc, char* sentence) {
    Sentence s = {0};
    strcpy(s.text, sentence);
    s.length = strlen(s.text);
    doc->sentences[doc->count++] = s;
}

void summarize(Document* doc, int maxSummaryLength) {
    int totalSentenceLength = 0;
    int summaryLength = 0;
    int i = 0;
    while (totalSentenceLength < maxSummaryLength && i < doc->count) {
        Sentence* s = &doc->sentences[i];
        totalSentenceLength += s->length;
        if (totalSentenceLength <= maxSummaryLength) {
            summaryLength += s->length;
            i++;
        }
    }
    printf("Summary:\n");
    for (int j = 0; j < i; j++) {
        Sentence* s = &doc->sentences[j];
        printf("%s ", s->text);
    }
    printf("\nTotal length: %d\n", summaryLength);
}

int main() {
    Document doc = {0};
    char sentence[MAX_SENTENCE_LENGTH];
    while (fgets(sentence, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        addSentence(&doc, sentence);
    }
    int maxSummaryLength;
    printf("Enter maximum summary length: ");
    scanf("%d", &maxSummaryLength);
    summarize(&doc, maxSummaryLength);
    return 0;
}