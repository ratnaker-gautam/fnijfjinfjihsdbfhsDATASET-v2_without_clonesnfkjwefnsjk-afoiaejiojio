//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: scientific
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_SENTENCE_LEN 1000
#define MAX_SENTENCES 1000
#define MIN_SENTENCE_LEN 10

typedef struct {
    char* text;
    int length;
} Sentence;

int main() {
    FILE* inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    char line[MAX_SENTENCE_LEN];
    int numSentences = 0;
    Sentence sentences[MAX_SENTENCES];

    while (fgets(line, MAX_SENTENCE_LEN, inputFile)!= NULL) {
        if (strlen(line) >= MIN_SENTENCE_LEN) {
            sentences[numSentences].text = strdup(line);
            sentences[numSentences].length = strlen(line);
            numSentences++;
        }
    }

    fclose(inputFile);

    int totalLength = 0;
    for (int i = 0; i < numSentences; i++) {
        totalLength += sentences[i].length;
    }

    int maxSentenceIndex = 0;
    for (int i = 1; i < numSentences; i++) {
        if (sentences[i].length > sentences[maxSentenceIndex].length) {
            maxSentenceIndex = i;
        }
    }

    printf("Longest sentence: %s\n", sentences[maxSentenceIndex].text);
    printf("Total number of words: %d\n", totalLength);

    return 0;
}