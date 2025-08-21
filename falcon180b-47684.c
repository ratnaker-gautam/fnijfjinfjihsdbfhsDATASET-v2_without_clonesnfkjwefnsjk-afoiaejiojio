//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_SENTENCES 1000

typedef struct {
    char sentence[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

typedef struct {
    Sentence sentences[MAX_SENTENCES];
    int numSentences;
} Text;

void addSentence(Text *text, char *sentence) {
    if (text->numSentences >= MAX_SENTENCES) {
        printf("Error: Maximum number of sentences reached.\n");
        return;
    }

    strcpy(text->sentences[text->numSentences].sentence, sentence);
    text->sentences[text->numSentences].length = strlen(sentence);
    text->numSentences++;
}

void summarizeText(Text *text, int numSentences) {
    int totalLength = 0;
    int i;

    for (i = 0; i < numSentences; i++) {
        totalLength += text->sentences[i].length;
    }

    printf("Summary:\n");
    for (i = 0; i < numSentences; i++) {
        printf("%s (%d characters)\n", text->sentences[i].sentence, text->sentences[i].length);
    }

    printf("\nTotal length: %d characters\n", totalLength);
}

int main() {
    Text text;
    int numSentences;

    memset(&text, 0, sizeof(Text));

    printf("Enter number of sentences: ");
    scanf("%d", &numSentences);

    int i;
    for (i = 0; i < numSentences; i++) {
        char sentence[MAX_SENTENCE_LENGTH];
        printf("Enter sentence %d: ", i+1);
        scanf("%s", sentence);
        addSentence(&text, sentence);
    }

    summarizeText(&text, numSentences);

    return 0;
}