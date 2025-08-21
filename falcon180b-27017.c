//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_WORDS_IN_SENTENCE 10
#define MAX_SENTENCES 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

typedef struct {
    char sentence[MAX_SENTENCE_LENGTH];
    int wordCount;
    WordFrequency words[MAX_WORDS_IN_SENTENCE];
} Sentence;

typedef struct {
    Sentence sentences[MAX_SENTENCES];
    int sentenceCount;
} Text;

void initializeText(Text* text) {
    text->sentenceCount = 0;
}

void addSentence(Text* text, const char* sentence) {
    if (text->sentenceCount >= MAX_SENTENCES) {
        printf("Error: Maximum number of sentences reached.\n");
        return;
    }

    Sentence* newSentence = &text->sentences[text->sentenceCount];
    strcpy(newSentence->sentence, sentence);
    newSentence->wordCount = 0;

    char* token = strtok(sentence, " ");
    while (token!= NULL) {
        if (newSentence->wordCount >= MAX_WORDS_IN_SENTENCE) {
            printf("Error: Maximum number of words in a sentence reached.\n");
            return;
        }

        WordFrequency* newWord = &newSentence->words[newSentence->wordCount];
        strcpy(newWord->word, token);
        newWord->frequency = 1;

        token = strtok(NULL, " ");
        newSentence->wordCount++;
    }

    text->sentenceCount++;
}

void printTextSummary(const Text* text) {
    if (text->sentenceCount == 0) {
        printf("No sentences found.\n");
        return;
    }

    printf("Sentence count: %d\n", text->sentenceCount);

    for (int i = 0; i < text->sentenceCount; i++) {
        printf("Sentence %d:\n", i+1);
        printf("Words: ");
        for (int j = 0; j < text->sentences[i].wordCount; j++) {
            printf("%s ", text->sentences[i].words[j].word);
        }
        printf("\n");
    }
}

int main() {
    Text text;
    initializeText(&text);

    char sentence[MAX_SENTENCE_LENGTH];
    while (fgets(sentence, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        addSentence(&text, sentence);
    }

    printTextSummary(&text);

    return 0;
}