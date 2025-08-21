//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 1000

struct WordFrequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

struct WordFrequency words[MAX_NUM_WORDS];
int numWords = 0;

int compareWords(const void* a, const void* b) {
    struct WordFrequency* wordA = (struct WordFrequency*)a;
    struct WordFrequency* wordB = (struct WordFrequency*)b;

    return strcmp(wordA->word, wordB->word);
}

void addWord(char* word) {
    int i;
    for (i = 0; i < numWords; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].frequency++;
            return;
        }
    }

    if (numWords >= MAX_NUM_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        exit(1);
    }

    strcpy(words[numWords].word, word);
    words[numWords].frequency = 1;
    numWords++;

    qsort(words, numWords, sizeof(struct WordFrequency), compareWords);
}

void printWords() {
    int i;
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }
}

int main() {
    FILE* file;
    char word[MAX_WORD_LENGTH];
    char line[1000];

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        char* token = strtok(line, ",.?!;:");

        while (token!= NULL) {
            int length = strlen(token);

            if (length > MAX_WORD_LENGTH) {
                printf("Warning: Word '%s' is too long and will be truncated.\n", token);
                length = MAX_WORD_LENGTH - 1;
            }

            strncpy(word, token, length);
            word[length] = '\0';

            addWord(word);

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    printWords();

    return 0;
}