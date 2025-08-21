//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 500
#define MAX_WORD_LENGTH 20
#define MAX_SENTENCE_LENGTH 100
#define MAX_SENTENCES 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

typedef struct {
    Word words[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

Sentence sentences[MAX_SENTENCES];
int numSentences;

void addWord(Sentence *sentence, char *word) {
    Word *newWord = &sentence->words[sentence->length];
    strcpy(newWord->word, word);
    newWord->length = strlen(word);
    sentence->length++;
}

void addSentence(char *sentence) {
    Sentence *newSentence = &sentences[numSentences];
    strcpy(newSentence->words[0].word, sentence);
    newSentence->words[0].length = strlen(sentence);
    newSentence->length = 1;
    numSentences++;
}

void translate() {
    for (int i = 0; i < numSentences; i++) {
        Sentence *sentence = &sentences[i];
        for (int j = 0; j < sentence->length; j++) {
            Word *word = &sentence->words[j];
            char *translatedWord = malloc(word->length + 1);
            for (int k = 0; k < word->length; k++) {
                char c = tolower(word->word[k]);
                if (isalpha(c)) {
                    c = 'z' - c + 'a';
                }
                translatedWord[k] = c;
            }
            translatedWord[word->length] = '\0';
            printf("%s ", translatedWord);
        }
        printf("\n");
    }
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    while (fgets(sentence, MAX_SENTENCE_LENGTH, stdin)) {
        addSentence(sentence);
    }
    translate();
    return 0;
}