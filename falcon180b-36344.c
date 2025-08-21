//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *w1 = (WordFrequency *)a;
    WordFrequency *w2 = (WordFrequency *)b;
    return strcmp(w1->word, w2->word);
}

void printFrequency(WordFrequency *wordFrequency, int numWords) {
    qsort(wordFrequency, numWords, sizeof(WordFrequency), compareWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequency[i].word, wordFrequency[i].count);
    }
}

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordFrequency wordFrequency[MAX_WORDS];
    int numWords = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *token = strtok(line, ",.!?;:");
        while (token!= NULL) {
            int length = strlen(token);
            if (length > 0 && length <= MAX_WORD_LENGTH) {
                strcpy(word, token);
                for (int i = 0; i < length; i++) {
                    word[i] = tolower(word[i]);
                }
                int index = 0;
                while (index < numWords && strcmp(wordFrequency[index].word, word)!= 0) {
                    index++;
                }
                if (index == numWords) {
                    strcpy(wordFrequency[numWords].word, word);
                    wordFrequency[numWords].count = 1;
                    numWords++;
                } else {
                    wordFrequency[index].count++;
                }
            }
            token = strtok(NULL, ",.!?;:");
        }
    }

    fclose(file);

    printFrequency(wordFrequency, numWords);

    return 0;
}