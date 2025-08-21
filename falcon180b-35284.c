//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: all-encompassing
#include <stdio.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 100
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
        printf("Error: Maximum number of sentences reached.\n");
        return;
    }

    strcpy(text->sentences[text->numSentences].text, sentence);
    text->sentences[text->numSentences].length = strlen(sentence);
    text->numSentences++;
}

void summarizeText(Text* text, int numSummarySentences) {
    int i, j;
    int totalLength = 0;

    for (i = 0; i < text->numSentences; i++) {
        totalLength += text->sentences[i].length;
    }

    int avgSentenceLength = totalLength / text->numSentences;
    int numSentencesToInclude = numSummarySentences * avgSentenceLength;

    for (i = 0, j = 0; i < text->numSentences && j < numSentencesToInclude; i++) {
        if (text->sentences[i].length <= avgSentenceLength) {
            printf("%s ", text->sentences[i].text);
            j++;
        }
    }

    printf("\n");
}

int main() {
    Text text;
    text.numSentences = 0;

    char sentence[MAX_SENTENCE_LENGTH];
    while (fgets(sentence, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        addSentence(&text, sentence);
    }

    int numSummarySentences;
    printf("Enter the number of summary sentences: ");
    scanf("%d", &numSummarySentences);

    summarizeText(&text, numSummarySentences);

    return 0;
}