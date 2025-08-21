//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100
#define HASH_SIZE 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    bool isCorrect;
} Word;

Word words[MAX_WORDS];
int numWords;

unsigned int hash(char *word) {
    unsigned int hash = 0;
    for (int i = 0; i < strlen(word); i++) {
        hash = (hash * 31) ^ (unsigned char)tolower(word[i]);
    }
    return hash % HASH_SIZE;
}

void addWord(char *word) {
    int index = hash(word);
    for (int i = index; i < HASH_SIZE; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].isCorrect = true;
            return;
        }
    }
    if (numWords >= MAX_WORDS) {
        printf("Maximum number of words reached\n");
        return;
    }
    strcpy(words[numWords].word, word);
    words[numWords].isCorrect = true;
    numWords++;
}

bool isCorrect(char *word) {
    int index = hash(word);
    for (int i = index; i < HASH_SIZE; i++) {
        if (strcmp(words[i].word, word) == 0) {
            return words[i].isCorrect;
        }
    }
    return false;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file_name>\n", argv[0]);
        return 1;
    }
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }
    char line[1000];
    while (fgets(line, 1000, file)!= NULL) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            addWord(word);
            word = strtok(NULL, ",.?!;:");
        }
    }
    fclose(file);
    return 0;
}