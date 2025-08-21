//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LEN 100
#define MAX_DICT_SIZE 10000

typedef struct {
    char word[MAX_WORD_LEN];
    int frequency;
} WordFrequency;

typedef struct {
    WordFrequency words[MAX_DICT_SIZE];
    int numWords;
} Dictionary;

int loadDictionary(Dictionary *dict, const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open dictionary file '%s'\n", filename);
        return 1;
    }

    char word[MAX_WORD_LEN];
    while (fscanf(fp, "%s %d", word, &dict->words[dict->numWords].frequency) == 2) {
        strcpy(dict->words[dict->numWords].word, word);
        dict->numWords++;

        if (dict->numWords >= MAX_DICT_SIZE) {
            printf("Error: dictionary is full (max %d words)\n", MAX_DICT_SIZE);
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

int isWordInDictionary(Dictionary *dict, const char *word) {
    for (int i = 0; i < dict->numWords; i++) {
        if (strcmp(dict->words[i].word, word) == 0) {
            return 1;
        }
    }

    return 0;
}

int main() {
    Dictionary dict;
    if (loadDictionary(&dict, "dictionary.txt")!= 0) {
        return 1;
    }

    char sentence[1000];
    printf("Enter a sentence to check for spelling errors:\n");
    fgets(sentence, sizeof(sentence), stdin);

    char *word = strtok(sentence, ",.?!;:");
    while (word!= NULL) {
        if (!isalpha(word[0])) {
            // Skip non-alpha characters
            word = strtok(NULL, ",.?!;:");
            continue;
        }

        char *p = word;
        while (isalpha(*p)) {
            p++;
        }
        *p = '\0';

        if (strlen(word) > MAX_WORD_LEN) {
            printf("Warning: word '%s' is too long (max %d characters)\n", word, MAX_WORD_LEN);
        } else if (!isWordInDictionary(&dict, word)) {
            printf("Error: unknown word '%s'\n", word);
        }

        word = strtok(NULL, ",.?!;:");
    }

    return 0;
}