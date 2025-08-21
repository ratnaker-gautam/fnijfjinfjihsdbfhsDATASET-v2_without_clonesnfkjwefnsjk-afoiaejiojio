//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICTIONARY_WORDS 1000
#define MAX_SUGGESTIONS 10

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} DictionaryWord;

DictionaryWord dictionary[MAX_DICTIONARY_WORDS];
int numDictionaryWords = 0;

void loadDictionary(const char* filename) {
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open dictionary file.\n");
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        int len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') {
            line[len - 1] = '\0';
        }
        if (len > 0) {
            dictionary[numDictionaryWords].word[0] = toupper(line[0]);
            strcpy(&dictionary[numDictionaryWords].word[1], &line[1]);
            dictionary[numDictionaryWords].frequency = 1;
            numDictionaryWords++;
        }
    }

    fclose(fp);
}

int compareWords(const void* a, const void* b) {
    const DictionaryWord* wordA = (const DictionaryWord*)a;
    const DictionaryWord* wordB = (const DictionaryWord*)b;
    return strcmp(wordA->word, wordB->word);
}

void suggestCorrections(const char* word) {
    int numSuggestions = 0;

    qsort(dictionary, numDictionaryWords, sizeof(DictionaryWord), compareWords);

    for (int i = 0; i < numDictionaryWords && numSuggestions < MAX_SUGGESTIONS; i++) {
        int j;
        for (j = 0; j < strlen(dictionary[i].word) && j < strlen(word); j++) {
            if (tolower(dictionary[i].word[j])!= tolower(word[j])) {
                break;
            }
        }
        if (j == strlen(word)) {
            printf("%s\n", dictionary[i].word);
            numSuggestions++;
        }
    }

    if (numSuggestions == 0) {
        printf("No suggestions found.\n");
    }
}

int main() {
    loadDictionary("dictionary.txt");

    char word[MAX_WORD_LENGTH];
    printf("Enter a word to check: ");
    scanf("%s", word);

    suggestCorrections(word);

    return 0;
}