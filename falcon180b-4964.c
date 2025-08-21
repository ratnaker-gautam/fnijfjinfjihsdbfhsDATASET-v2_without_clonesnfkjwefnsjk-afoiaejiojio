//Falcon-180B DATASET v1.0 Category: Image Classification system ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_VOCABULARY_SIZE 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

typedef struct {
    WordFrequency vocabulary[MAX_VOCABULARY_SIZE];
    int vocabularySize;
    int documentSize;
} TextClassifier;

void initializeVocabulary(TextClassifier* tc) {
    tc->vocabularySize = 0;
    tc->documentSize = 0;
}

int addWordToVocabulary(TextClassifier* tc, const char* word) {
    WordFrequency* wf = tc->vocabulary;
    int i;

    for (i = 0; i < tc->vocabularySize; i++) {
        if (strcmp(wf[i].word, word) == 0) {
            wf[i].count++;
            return 1;
        }
    }

    if (tc->vocabularySize >= MAX_VOCABULARY_SIZE) {
        return 0;
    }

    strcpy(wf[tc->vocabularySize].word, word);
    wf[tc->vocabularySize].count = 1;
    tc->vocabularySize++;

    return 1;
}

void addDocumentToClassifier(TextClassifier* tc, const char* document) {
    char* word = strtok(document, ",.?!;:");
    while (word!= NULL) {
        if (addWordToVocabulary(tc, word)) {
            tc->documentSize++;
        }
        word = strtok(NULL, ",.?!;:");
    }
}

int classifyDocument(TextClassifier* tc, const char* document) {
    char* word = strtok(document, ",.?!;:");
    int i;
    int numMatches = 0;

    while (word!= NULL) {
        for (i = 0; i < tc->vocabularySize; i++) {
            if (strcmp(tc->vocabulary[i].word, word) == 0) {
                numMatches++;
                break;
            }
        }
        word = strtok(NULL, ",.?!;:");
    }

    return numMatches;
}

int main() {
    TextClassifier tc;
    initializeVocabulary(&tc);
    addDocumentToClassifier(&tc, "The quick brown fox jumps over the lazy dog. The lazy dog is not amused.");
    addDocumentToClassifier(&tc, "The quick brown fox jumps over the lazy dog. The lazy dog is not amused. The lazy dog is not amused.");
    addDocumentToClassifier(&tc, "The lazy dog is not amused.");
    addDocumentToClassifier(&tc, "The quick brown fox jumps over the lazy dog. The quick brown fox jumps over the lazy dog. The quick brown fox jumps over the lazy dog.");

    int numMatches = classifyDocument(&tc, "The quick brown fox jumps over the lazy dog. The lazy dog is not amused.");
    printf("Number of matches: %d\n", numMatches);

    return 0;
}