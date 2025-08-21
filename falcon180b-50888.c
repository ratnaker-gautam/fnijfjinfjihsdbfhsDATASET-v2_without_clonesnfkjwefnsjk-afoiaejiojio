//Falcon-180B DATASET v1.0 Category: Data mining ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void* a, const void* b) {
    WordFrequency* wordA = (WordFrequency*)a;
    WordFrequency* wordB = (WordFrequency*)b;
    return strcmp(wordA->word, wordB->word);
}

int main() {
    char input[1000000];
    char word[MAX_WORD_LENGTH];
    char* token;
    FILE* file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }
    WordFrequency words[MAX_WORDS];
    int numWords = 0;
    while (fgets(input, sizeof(input), file)!= NULL) {
        token = strtok(input, ",.?!;:");
        while (token!= NULL) {
            strcpy(word, token);
            for (int i = 0; i < strlen(word); i++) {
                word[i] = tolower(word[i]);
            }
            if (strlen(word) > 0) {
                WordFrequency* foundWord = NULL;
                for (int i = 0; i < numWords; i++) {
                    if (strcmp(words[i].word, word) == 0) {
                        foundWord = &words[i];
                        break;
                    }
                }
                if (foundWord == NULL) {
                    if (numWords >= MAX_WORDS) {
                        printf("Error: Maximum number of words reached.\n");
                        exit(1);
                    }
                    strcpy(foundWord->word, word);
                    foundWord->frequency = 1;
                    numWords++;
                } else {
                    foundWord->frequency++;
                }
            }
            token = strtok(NULL, ",.?!;:");
        }
    }
    fclose(file);
    qsort(words, numWords, sizeof(WordFrequency), compareWords);
    printf("Word\tFrequency\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].frequency);
    }
    return 0;
}