//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: romantic
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 50
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

void initialize(WordFrequency *array, int size) {
    for (int i = 0; i < size; i++) {
        array[i].word[0] = '\0';
        array[i].frequency = 0;
    }
}

bool compare(const void *a, const void *b) {
    WordFrequency *word1 = (WordFrequency *) a;
    WordFrequency *word2 = (WordFrequency *) b;

    return strcmp(word1->word, word2->word) > 0;
}

void countWords(char *text, int textLength, WordFrequency *array, int size) {
    char *token = strtok(text, ",.?!;:\"'()[]{}<>");
    while (token!= NULL && size > 0) {
        int wordLength = strlen(token);
        if (wordLength > 0 && wordLength <= MAX_WORD_LENGTH) {
            for (int i = 0; i < size; i++) {
                if (array[i].word[0] == '\0' || strcmp(array[i].word, token)!= 0) {
                    strcpy(array[i].word, token);
                    array[i].frequency++;
                    break;
                }
            }
        }
        token = strtok(NULL, ",.?!;:\"'()[]{}<>");
    }

    qsort(array, size, sizeof(WordFrequency), compare);
}

void printWords(WordFrequency *array, int size) {
    for (int i = 0; i < size; i++) {
        if (array[i].word[0]!= '\0') {
            printf("%s: %d\n", array[i].word, array[i].frequency);
        }
    }
}

int main() {
    char text[100000];
    printf("Enter a romantic text:\n");
    fgets(text, sizeof(text), stdin);

    int textLength = strlen(text);
    if (textLength == 0) {
        printf("Empty text!\n");
        return 1;
    }

    WordFrequency array[MAX_WORDS];
    initialize(array, MAX_WORDS);

    countWords(text, textLength, array, MAX_WORDS);
    printf("The most frequent words in the text:\n");
    printWords(array, MAX_WORDS);

    return 0;
}