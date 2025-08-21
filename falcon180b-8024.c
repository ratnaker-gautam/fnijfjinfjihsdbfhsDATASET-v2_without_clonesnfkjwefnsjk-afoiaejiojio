//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    char translation[MAX_WORD_LENGTH];
} WordTranslation;

void loadWords(WordTranslation words[], int numWords) {
    // Load translations from a file or hardcode them here
    for (int i = 0; i < numWords; i++) {
        strcpy(words[i].word, "hello");
        strcpy(words[i].translation, "hola");
    }
}

bool translate(char* input, char* output, WordTranslation words[], int numWords) {
    int inputLen = strlen(input);
    int outputLen = 0;

    for (int i = 0; i < inputLen; i++) {
        bool foundMatch = false;
        for (int j = 0; j < numWords; j++) {
            if (input[i] == words[j].word[0]) {
                int wordLen = strlen(words[j].word);
                if (inputLen - i >= wordLen &&!strncmp(input + i, words[j].word, wordLen)) {
                    strncat(output, words[j].translation, MAX_WORD_LENGTH - outputLen);
                    i += wordLen - 1;
                    outputLen += wordLen;
                    foundMatch = true;
                    break;
                }
            }
        }
        if (!foundMatch) {
            strncat(output, &input[i], 1);
            outputLen++;
        }
    }

    return true;
}

int main() {
    WordTranslation words[MAX_WORDS];
    loadWords(words, 1);

    char input[MAX_WORD_LENGTH];
    printf("Enter a sentence: ");
    fgets(input, MAX_WORD_LENGTH, stdin);

    char output[MAX_WORD_LENGTH];
    translate(input, output, words, 1);

    printf("Translation: %s\n", output);

    return 0;
}