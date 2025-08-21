//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_WORDS_IN_SENTENCE 20
#define MAX_SENTENCES 100
#define MAX_WORDS_IN_SUMMARY 50

struct Sentence {
    char words[MAX_SENTENCE_LENGTH];
    int length;
};

struct Summary {
    char text[MAX_WORDS_IN_SUMMARY];
    int length;
};

void tokenize(char* sentence, struct Sentence* tokens) {
    int i = 0;
    int j = 0;
    while (i < strlen(sentence)) {
        if (isalpha(sentence[i])) {
            tokens[j].words[i] = tolower(sentence[i]);
            i++;
            j++;
        } else {
            i++;
        }
    }
    tokens[j].length = i;
}

void generateSummary(struct Sentence* sentences, int numSentences, struct Summary* summary) {
    int i = 0;
    int j = 0;
    for (i = 0; i < numSentences; i++) {
        if (sentences[i].length > 0) {
            strcat(summary->text, sentences[i].words);
            strcat(summary->text, " ");
        }
    }
    summary->length = strlen(summary->text);
}

int main() {
    int numSentences = 0;
    char input[MAX_SENTENCE_LENGTH];
    struct Sentence sentences[MAX_SENTENCES];
    struct Summary summary;

    printf("Enter sentences:\n");
    while (numSentences < MAX_SENTENCES && fgets(input, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        tokenize(input, &sentences[numSentences]);
        numSentences++;
    }

    generateSummary(sentences, numSentences, &summary);

    printf("Summary:\n");
    printf("%s\n", summary.text);

    return 0;
}