//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_SENTENCES 100
#define MAX_WORDS_PER_SENTENCE 10

typedef struct {
    char word[MAX_SENTENCE_LENGTH];
    int frequency;
} WordFrequency;

typedef struct {
    char sentence[MAX_SENTENCE_LENGTH];
    WordFrequency words[MAX_WORDS_PER_SENTENCE];
    int numWords;
} Sentence;

typedef struct {
    Sentence sentences[MAX_SENTENCES];
    int numSentences;
} Text;

void initializeWordFrequency(WordFrequency *wordFrequency) {
    memset(wordFrequency, 0, sizeof(WordFrequency));
}

void addWord(Text *text, char *word) {
    int i, j;
    for (i = 0; i < text->numSentences; i++) {
        for (j = 0; j < text->sentences[i].numWords; j++) {
            if (strcmp(word, text->sentences[i].words[j].word) == 0) {
                text->sentences[i].words[j].frequency++;
                return;
            }
        }
    }
    for (i = 0; i < text->numSentences; i++) {
        if (text->sentences[i].numWords == MAX_WORDS_PER_SENTENCE) {
            continue;
        }
        strcpy(text->sentences[i].words[text->sentences[i].numWords].word, word);
        text->sentences[i].words[text->sentences[i].numWords].frequency = 1;
        text->sentences[i].numWords++;
        return;
    }
}

void addSentence(Text *text, char *sentence) {
    int i;
    if (text->numSentences == MAX_SENTENCES) {
        return;
    }
    for (i = 0; i < strlen(sentence); i++) {
        if (sentence[i] == '.' || sentence[i] == '?' || sentence[i] == '!') {
            char word[MAX_SENTENCE_LENGTH];
            int j;
            for (j = 0; j < i; j++) {
                strncat(word, &sentence[j], 1);
            }
            addWord(text, word);
            i--;
        }
    }
    strcpy(text->sentences[text->numSentences].sentence, sentence);
    text->sentences[text->numSentences].numWords = 0;
    text->numSentences++;
}

void printWordFrequency(WordFrequency *wordFrequency) {
    printf("Word: %s, Frequency: %d\n", wordFrequency->word, wordFrequency->frequency);
}

void printSentence(Sentence *sentence) {
    int i;
    printf("Sentence: %s\n", sentence->sentence);
    for (i = 0; i < sentence->numWords; i++) {
        printWordFrequency(&sentence->words[i]);
    }
}

void printText(Text *text) {
    int i;
    for (i = 0; i < text->numSentences; i++) {
        printSentence(&text->sentences[i]);
    }
}

int main() {
    Text text;
    char input[MAX_SENTENCE_LENGTH];
    initializeWordFrequency(&text);
    while (fgets(input, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        addSentence(&text, input);
    }
    printText(&text);
    return 0;
}