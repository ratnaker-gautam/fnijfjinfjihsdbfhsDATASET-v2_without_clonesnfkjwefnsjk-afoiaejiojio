//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORDS][50];
    int frequency[MAX_WORDS];
} Dictionary;

void initializeDictionary(Dictionary* dict) {
    for (int i = 0; i < MAX_WORDS; i++) {
        dict->word[i][0] = '\0';
        dict->frequency[i] = 0;
    }
}

int compareWords(const void* a, const void* b) {
    return strcmp(*(char**)a, *(char**)b);
}

void addToDictionary(Dictionary* dict, char* word) {
    int index = 0;
    for (int i = 0; i < MAX_WORDS && dict->word[i][0]!= '\0'; i++) {
        if (strcmp(dict->word[i], word) == 0) {
            dict->frequency[i]++;
            return;
        }
    }
    if (index == MAX_WORDS) {
        printf("Dictionary is full.\n");
        return;
    }
    strcpy(dict->word[index], word);
    dict->frequency[index] = 1;
}

void printDictionary(Dictionary* dict) {
    qsort(dict->word, MAX_WORDS, sizeof(char*), compareWords);
    for (int i = 0; i < MAX_WORDS && dict->word[i][0]!= '\0'; i++) {
        printf("%s: %d\n", dict->word[i], dict->frequency[i]);
    }
}

int main() {
    srand(time(NULL));
    Dictionary dict;
    initializeDictionary(&dict);

    char* words[] = {"hello", "world", "how", "are", "you", "doing", "today", "i", "am", "fine", "thank", "you", "and", "what", "about", "yourself", "my", "name", "is", "bob", "nice", "to", "meet", "you", "do", "you", "speak", "alien", "language", "yes", "no", "maybe", "so", "what", "can", "i", "help", "you", "with", "today", "?"};

    for (int i = 0; i < sizeof(words) / sizeof(char*); i++) {
        addToDictionary(&dict, words[i]);
    }

    printDictionary(&dict);

    return 0;
}