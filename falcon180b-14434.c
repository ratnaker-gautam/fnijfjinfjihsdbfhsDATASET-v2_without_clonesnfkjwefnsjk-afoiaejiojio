//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000000
#define WORD_LENGTH_MAX 100

typedef struct {
    char word[WORD_LENGTH_MAX];
    int count;
} WordFrequency;

int compareWords(const void* a, const void* b) {
    const WordFrequency* wordA = (const WordFrequency*) a;
    const WordFrequency* wordB = (const WordFrequency*) b;
    return strcmp(wordA->word, wordB->word);
}

char* removePunctuation(char* word) {
    char* newWord = malloc(strlen(word) + 1);
    int i = 0;
    for (int j = 0; word[j]!= '\0'; j++) {
        if (!isalpha(word[j])) {
            continue;
        }
        newWord[i++] = word[j];
    }
    newWord[i] = '\0';
    return newWord;
}

int main() {
    FILE* file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    WordFrequency* words = malloc(MAX_WORDS * sizeof(WordFrequency));
    int numWords = 0;

    char line[1000];
    while (fgets(line, sizeof(line), file)!= NULL) {
        char* word = strtok(line, ",.?!;:\"'");
        while (word!= NULL) {
            char* newWord = removePunctuation(word);
            int index = 0;
            while (index < numWords && strcmp(words[index].word, newWord)!= 0) {
                index++;
            }
            if (index == numWords) {
                if (numWords >= MAX_WORDS) {
                    printf("Maximum number of words reached.\n");
                    return 1;
                }
                strcpy(words[numWords].word, newWord);
                words[numWords].count = 1;
                numWords++;
            } else {
                words[index].count++;
            }
            free(newWord);
            word = strtok(NULL, ",.?!;:\"'");
        }
    }

    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    free(words);
    fclose(file);

    return 0;
}