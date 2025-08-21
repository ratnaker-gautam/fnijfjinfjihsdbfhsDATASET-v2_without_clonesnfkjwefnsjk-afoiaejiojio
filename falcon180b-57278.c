//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: systematic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_DOCUMENT_LENGTH 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

typedef struct {
    WordFrequency words[MAX_DOCUMENT_LENGTH];
    int numWords;
} Document;

void initializeDocument(Document *document) {
    document->numWords = 0;
    for (int i = 0; i < MAX_DOCUMENT_LENGTH; i++) {
        document->words[i].frequency = 0;
    }
}

void addWord(Document *document, char *word) {
    int length = strlen(word);
    if (length > MAX_WORD_LENGTH) {
        length = MAX_WORD_LENGTH;
    }
    strncpy(document->words[document->numWords].word, word, length);
    document->words[document->numWords].frequency++;
    document->numWords++;
}

void printDocument(Document *document) {
    printf("Document has %d words:\n", document->numWords);
    for (int i = 0; i < document->numWords; i++) {
        printf("%s: %d\n", document->words[i].word, document->words[i].frequency);
    }
}

void initializeWordFrequency(WordFrequency *wordFrequency) {
    wordFrequency->frequency = 0;
}

void addFrequency(WordFrequency *wordFrequency) {
    wordFrequency->frequency++;
}

void printWordFrequency(WordFrequency *wordFrequency) {
    printf("%s: %d\n", wordFrequency->word, wordFrequency->frequency);
}

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *) a;
    WordFrequency *wordB = (WordFrequency *) b;
    return strcmp(wordA->word, wordB->word);
}

int main() {
    Document document;
    initializeDocument(&document);

    char input[MAX_DOCUMENT_LENGTH];
    while (fgets(input, MAX_DOCUMENT_LENGTH, stdin)!= NULL) {
        char *word = strtok(input, " \n\t\r");
        while (word!= NULL) {
            addWord(&document, word);
            word = strtok(NULL, " \n\t\r");
        }
    }

    qsort(document.words, document.numWords, sizeof(WordFrequency), compareWords);

    printf("Document sorted by word frequency:\n");
    for (int i = 0; i < document.numWords; i++) {
        printWordFrequency(&document.words[i]);
    }

    return 0;
}