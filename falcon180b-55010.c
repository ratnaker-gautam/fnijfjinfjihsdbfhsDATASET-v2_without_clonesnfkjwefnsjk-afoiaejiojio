//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICTIONARY_SIZE 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    bool isInDictionary;
} Word;

typedef struct {
    Word words[MAX_DICTIONARY_SIZE];
    int size;
} Dictionary;

void initializeDictionary(Dictionary *dict) {
    dict->size = 0;
}

void addWordToDictionary(Dictionary *dict, char *word) {
    if (dict->size >= MAX_DICTIONARY_SIZE) {
        printf("Dictionary is full.\n");
        return;
    }

    Word newWord;
    strcpy(newWord.word, word);
    newWord.isInDictionary = true;

    dict->words[dict->size] = newWord;
    dict->size++;
}

bool isWordInDictionary(Dictionary *dict, char *word) {
    for (int i = 0; i < dict->size; i++) {
        if (strcmp(dict->words[i].word, word) == 0) {
            return dict->words[i].isInDictionary;
        }
    }
    return false;
}

void spellCheck(char *text, Dictionary *dict) {
    char word[MAX_WORD_LENGTH];
    int index = 0;

    while (text[index]!= '\0') {
        if (isalpha(text[index])) {
            word[0] = tolower(text[index]);
            index++;

            while (isalpha(text[index])) {
                strcat(word, tolower(text[index]));
                index++;
            }

            word[strlen(word) - 1] = '\0';

            if (!isWordInDictionary(dict, word)) {
                printf("Possible spelling mistake: %s\n", word);
            }
        } else {
            index++;
        }
    }
}

int main() {
    Dictionary dict;
    initializeDictionary(&dict);

    addWordToDictionary(&dict, "hello");
    addWordToDictionary(&dict, "world");

    char *text = "Hello, world! How are you?";

    spellCheck(text, &dict);

    return 0;
}