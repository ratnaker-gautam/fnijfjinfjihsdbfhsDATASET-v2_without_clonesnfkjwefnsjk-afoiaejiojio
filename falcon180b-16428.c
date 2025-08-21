//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_NUM_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

void initializeWordFrequencyArray(WordFrequency *wordFrequencyArray) {
    for (int i = 0; i < MAX_NUM_WORDS; i++) {
        wordFrequencyArray[i].word[0] = '\0';
        wordFrequencyArray[i].frequency = 0;
    }
}

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *)a;
    WordFrequency *wordB = (WordFrequency *)b;

    return strcmp(wordA->word, wordB->word);
}

void countWords(char *text, WordFrequency *wordFrequencyArray) {
    char *word = strtok(text, ",.?!;");

    while (word!= NULL) {
        int length = strlen(word);
        if (length > MAX_WORD_LENGTH) {
            length = MAX_WORD_LENGTH;
        }

        strncpy(wordFrequencyArray->word, word, length);
        wordFrequencyArray->word[length] = '\0';

        int index = bsearch(wordFrequencyArray, wordFrequencyArray, MAX_NUM_WORDS, sizeof(WordFrequency), compareWords);

        if (index == MAX_NUM_WORDS) {
            printf("Word \"%s\" not found\n", word);
        } else {
            wordFrequencyArray[index].frequency++;
        }

        word = strtok(NULL, ",.?!;");
    }
}

void printWordFrequency(WordFrequency *wordFrequencyArray) {
    qsort(wordFrequencyArray, MAX_NUM_WORDS, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < MAX_NUM_WORDS; i++) {
        if (wordFrequencyArray[i].frequency > 0) {
            printf("%s: %d\n", wordFrequencyArray[i].word, wordFrequencyArray[i].frequency);
        }
    }
}

int main() {
    char text[100000];
    WordFrequency wordFrequencyArray[MAX_NUM_WORDS];

    initializeWordFrequencyArray(wordFrequencyArray);

    printf("Enter text:\n");
    fgets(text, sizeof(text), stdin);

    countWords(text, wordFrequencyArray);
    printWordFrequency(wordFrequencyArray);

    return 0;
}