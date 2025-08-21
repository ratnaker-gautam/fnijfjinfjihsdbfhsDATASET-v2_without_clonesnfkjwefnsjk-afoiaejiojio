//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TRUE 1
#define FALSE 0
#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    int length;
    char word[MAX_WORD_LENGTH];
} Word;

typedef struct {
    int count;
    Word words[MAX_WORDS];
} Dictionary;

void initDictionary(Dictionary* dict) {
    dict->count = 0;
}

void addWord(Dictionary* dict, char* word) {
    if (dict->count >= MAX_WORDS) {
        printf("Dictionary is full!\n");
        return;
    }

    Word newWord;
    strcpy(newWord.word, word);
    newWord.length = strlen(word);

    dict->words[dict->count++] = newWord;
}

int searchWord(Dictionary* dict, char* word) {
    for (int i = 0; i < dict->count; i++) {
        if (strcmp(dict->words[i].word, word) == 0) {
            return i;
        }
    }

    return -1;
}

void translate(Dictionary* dict, char* input) {
    char* token = strtok(input, " ");

    while (token!= NULL) {
        int index = searchWord(dict, token);

        if (index!= -1) {
            printf("%s -> %s\n", token, dict->words[index].word);
        } else {
            printf("%s -> (Not found)\n", token);
        }

        token = strtok(NULL, " ");
    }
}

int main() {
    Dictionary dict;
    initDictionary(&dict);

    addWord(&dict, "cat");
    addWord(&dict, "dog");
    addWord(&dict, "bird");
    addWord(&dict, "fish");

    char* input = "The cat sat on the mat";
    translate(&dict, input);

    return 0;
}