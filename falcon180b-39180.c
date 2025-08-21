//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 5000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

void generateRandomString(char* str, int length) {
    const char alphanum[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
    for (int i = 0; i < length; ++i) {
        str[i] = alphanum[rand() % (sizeof(alphanum) - 1)];
    }
    str[length] = '\0';
}

int compareStrings(const void* a, const void* b) {
    return strcmp(*(char**)a, *(char**)b);
}

int main() {
    srand(time(NULL));

    char* words[MAX_WORDS];
    int numWords = 0;

    FILE* dictionaryFile = fopen("dictionary.txt", "r");
    if (dictionaryFile == NULL) {
        printf("Error: could not open dictionary file.\n");
        return 1;
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, sizeof(line), dictionaryFile)!= NULL) {
        char* word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Error: dictionary is too large.\n");
                fclose(dictionaryFile);
                return 1;
            }
            words[numWords] = strdup(word);
            ++numWords;
            word = strtok(NULL, ",.?!;:");
        }
    }
    fclose(dictionaryFile);

    qsort(words, numWords, sizeof(char*), compareStrings);

    for (int i = 0; i < numWords; ++i) {
        printf("%s\n", words[i]);
    }

    return 0;
}