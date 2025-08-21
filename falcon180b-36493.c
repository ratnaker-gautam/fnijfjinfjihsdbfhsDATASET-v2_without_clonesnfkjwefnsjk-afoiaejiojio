//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_SENTENCES 1000
#define MIN_SENTENCE_LENGTH 5

typedef struct {
    char sentence[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

void readSentences(Sentence sentences[], int *numSentences) {
    FILE *file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    char line[MAX_SENTENCE_LENGTH];
    int sentenceNum = 0;

    while (fgets(line, MAX_SENTENCE_LENGTH, file)!= NULL) {
        int length = strlen(line);
        if (length >= MIN_SENTENCE_LENGTH) {
            strcpy(sentences[sentenceNum].sentence, line);
            sentences[sentenceNum].length = length;
            sentenceNum++;
        }
    }

    fclose(file);
    *numSentences = sentenceNum;
}

void sortSentences(Sentence sentences[], int numSentences) {
    for (int i = 0; i < numSentences - 1; i++) {
        for (int j = i + 1; j < numSentences; j++) {
            if (sentences[j].length < sentences[i].length) {
                Sentence temp = sentences[i];
                sentences[i] = sentences[j];
                sentences[j] = temp;
            }
        }
    }
}

void printSummary(Sentence sentences[], int numSentences, int numSummarySentences) {
    for (int i = 0; i < numSummarySentences && i < numSentences; i++) {
        printf("%s\n", sentences[i].sentence);
    }
}

int main() {
    Sentence sentences[MAX_SENTENCES];
    int numSentences;

    readSentences(sentences, &numSentences);

    if (numSentences == 0) {
        printf("No sentences found.\n");
        return 1;
    }

    int numSummarySentences = (numSentences > 5)? 5 : numSentences;

    sortSentences(sentences, numSentences);

    printSummary(sentences, numSentences, numSummarySentences);

    return 0;
}