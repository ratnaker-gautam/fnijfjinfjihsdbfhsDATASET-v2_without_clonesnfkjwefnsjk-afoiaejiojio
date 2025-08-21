//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: Ken Thompson
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICTIONARY_SIZE 100000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

typedef struct {
    WordFrequency words[MAX_DICTIONARY_SIZE];
    int size;
} Dictionary;

int compareWords(const void *a, const void *b) {
    const WordFrequency *wordA = (const WordFrequency *)a;
    const WordFrequency *wordB = (const WordFrequency *)b;

    return strcmp(wordA->word, wordB->word);
}

void addWord(Dictionary *dict, char *word) {
    WordFrequency *existingWord = bsearch(word, dict->words, dict->size, sizeof(WordFrequency), compareWords);

    if (existingWord!= NULL) {
        existingWord->count++;
    } else {
        if (dict->size >= MAX_DICTIONARY_SIZE) {
            printf("Dictionary is full. Unable to add word.\n");
            return;
        }

        strcpy(existingWord->word, word);
        existingWord->count = 1;
        dict->size++;
    }
}

int isWordInDictionary(Dictionary *dict, char *word) {
    WordFrequency *existingWord = bsearch(word, dict->words, dict->size, sizeof(WordFrequency), compareWords);

    return (existingWord!= NULL);
}

void printDictionary(Dictionary *dict) {
    qsort(dict->words, dict->size, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < dict->size; i++) {
        printf("%s: %d\n", dict->words[i].word, dict->words[i].count);
    }
}

int main() {
    FILE *file;
    char word[MAX_WORD_LENGTH];
    char line[1024];
    Dictionary dict = {0};

    file = fopen("dictionary.txt", "r");

    if (file == NULL) {
        printf("Unable to open dictionary file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        int wordLength = strlen(line);

        if (wordLength > MAX_WORD_LENGTH) {
            printf("Word is too long: %s\n", line);
            continue;
        }

        strcpy(word, line);
        addWord(&dict, word);
    }

    fclose(file);

    char text[1024];

    printf("Enter text to spell check:\n");
    fgets(text, sizeof(text), stdin);

    char *token = strtok(text, ",.?!;:");

    while (token!= NULL) {
        int wordLength = strlen(token);

        if (wordLength > MAX_WORD_LENGTH) {
            printf("Word is too long: %s\n", token);
        } else if (!isalpha(token[0])) {
            printf("Word must start with a letter: %s\n", token);
        } else if (!isWordInDictionary(&dict, token)) {
            printf("Possible spelling error: %s\n", token);
        }

        token = strtok(NULL, ",.?!;:");
    }

    return 0;
}