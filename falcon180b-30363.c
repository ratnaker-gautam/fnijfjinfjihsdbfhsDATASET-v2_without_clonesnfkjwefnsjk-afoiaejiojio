//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: ultraprecise
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void loadDictionary(char* filename, WordFrequency* dictionary) {
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open dictionary file %s\n", filename);
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        char* word = strtok(line, " \n\r\t");
        while (word!= NULL) {
            strcpy(dictionary[hash(word)].word, word);
            dictionary[hash(word)].count++;
            word = strtok(NULL, " \n\r\t");
        }
    }

    fclose(fp);
}

int hash(char* word) {
    int hash = 0;
    while (*word!= '\0') {
        hash = (hash * 31) ^ tolower(*word++);
    }
    return hash % MAX_WORDS;
}

int compare(const void* a, const void* b) {
    WordFrequency* wordA = (WordFrequency*)a;
    WordFrequency* wordB = (WordFrequency*)b;

    return strcmp(wordA->word, wordB->word);
}

void spellCheck(char* filename, WordFrequency* dictionary) {
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        char* word = strtok(line, " \n\r\t");
        while (word!= NULL) {
            int index = hash(word);
            WordFrequency* wordFrequency = &dictionary[index];

            if (strcmp(word, wordFrequency->word)!= 0) {
                printf("Possible spelling mistake: %s -> %s\n", word, wordFrequency->word);
            }

            word = strtok(NULL, " \n\r\t");
        }
    }

    fclose(fp);
}

int main() {
    WordFrequency dictionary[MAX_WORDS];
    loadDictionary("dictionary.txt", dictionary);

    spellCheck("example.txt", dictionary);

    return 0;
}