//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 1000

typedef struct {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

typedef struct {
    Sentence sentences[MAX_SENTENCES];
    int numSentences;
} Text;

void addSentence(Text* text, char* sentence) {
    if (text->numSentences >= MAX_SENTENCES) {
        printf("Error: maximum number of sentences reached\n");
        return;
    }

    int i = 0;
    while (i < MAX_SENTENCE_LENGTH && sentence[i]!= '\0') {
        if (i >= MAX_SENTENCE_LENGTH - 1) {
            printf("Error: sentence too long\n");
            return;
        }

        if (isalpha(sentence[i])) {
            text->sentences[text->numSentences].text[i] = tolower(sentence[i]);
            text->sentences[text->numSentences].length++;
        }

        i++;
    }

    text->numSentences++;
}

void summarizeText(Text* text, int numSentences) {
    if (numSentences > text->numSentences) {
        printf("Error: number of sentences exceeds total number\n");
        return;
    }

    int i = 0;
    for (i = 0; i < numSentences; i++) {
        printf("%s\n", text->sentences[i].text);
    }
}

int main() {
    Text text;
    text.numSentences = 0;

    char sentence[MAX_SENTENCE_LENGTH];
    while (fgets(sentence, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        addSentence(&text, sentence);
    }

    int numSentences;
    printf("Enter the number of sentences to summarize: ");
    scanf("%d", &numSentences);

    summarizeText(&text, numSentences);

    return 0;
}