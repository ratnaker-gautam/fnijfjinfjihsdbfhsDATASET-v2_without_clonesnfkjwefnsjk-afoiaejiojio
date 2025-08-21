//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_WORD_LENGTH 20
#define MAX_SENTENCES 1000
#define MAX_WORDS 5000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

typedef struct {
    char sentence[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

typedef struct {
    Sentence sentences[MAX_SENTENCES];
    int numSentences;
} Document;

void initDocument(Document* doc) {
    doc->numSentences = 0;
}

void addSentence(Document* doc, char* sentence) {
    if (doc->numSentences >= MAX_SENTENCES) {
        printf("Error: Maximum number of sentences reached.\n");
        exit(1);
    }

    int length = strlen(sentence);
    if (length >= MAX_SENTENCE_LENGTH) {
        printf("Error: Sentence is too long.\n");
        exit(1);
    }

    strcpy(doc->sentences[doc->numSentences].sentence, sentence);
    doc->sentences[doc->numSentences].length = length;
    doc->numSentences++;
}

void analyzeSentiment(Document* doc) {
    int totalWords = 0;
    int positiveWords = 0;
    int negativeWords = 0;

    for (int i = 0; i < doc->numSentences; i++) {
        char* sentence = doc->sentences[i].sentence;
        int length = doc->sentences[i].length;

        char* word = strtok(sentence, " ");
        while (word!= NULL) {
            totalWords++;

            if (isupper(word[0])) {
                positiveWords++;
            } else if (islower(word[0])) {
                negativeWords++;
            }

            word = strtok(NULL, " ");
        }
    }

    printf("Total words: %d\n", totalWords);
    printf("Positive words: %d\n", positiveWords);
    printf("Negative words: %d\n", negativeWords);
}

int main() {
    Document doc;
    initDocument(&doc);

    char input[MAX_SENTENCE_LENGTH];
    while (fgets(input, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        addSentence(&doc, input);
    }

    analyzeSentiment(&doc);

    return 0;
}