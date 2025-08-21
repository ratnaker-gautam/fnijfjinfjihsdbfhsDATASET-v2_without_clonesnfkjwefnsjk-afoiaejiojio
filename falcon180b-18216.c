//Falcon-180B DATASET v1.0 Category: Text processing ; Style: sophisticated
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

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *) a;
    WordFrequency *wordB = (WordFrequency *) b;

    if (wordA->frequency > wordB->frequency) {
        return -1;
    } else if (wordA->frequency < wordB->frequency) {
        return 1;
    } else {
        return 0;
    }
}

void countWords(char *text, WordFrequency *wordFrequencies, int numWords) {
    char *word = strtok(text, " \t\n\r\f\v,.?!;:\"'()[]{}<>");
    while (word!= NULL && numWords > 0) {
        int i;
        for (i = 0; i < strlen(word); i++) {
            if (!isalpha(word[i])) {
                word[i] = '\0';
            }
        }
        int wordIndex = 0;
        while (wordFrequencies[wordIndex].word[0]!= '\0' && strcmp(word, wordFrequencies[wordIndex].word)!= 0) {
            wordIndex++;
        }
        if (wordFrequencies[wordIndex].word[0] == '\0') {
            strcpy(wordFrequencies[wordIndex].word, word);
            wordFrequencies[wordIndex].frequency = 1;
        } else {
            wordFrequencies[wordIndex].frequency++;
        }
        numWords--;
        word = strtok(NULL, " \t\n\r\f\v,.?!;:\"'()[]{}<>");
    }
}

void printWordFrequencies(WordFrequency *wordFrequencies, int numWords) {
    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);
    printf("Word\tFrequency\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }
}

int main() {
    char text[1000000];
    printf("Enter the text: ");
    fgets(text, sizeof(text), stdin);

    WordFrequency wordFrequencies[MAX_WORDS];
    int numWords = 0;

    countWords(text, wordFrequencies, MAX_WORDS);
    numWords = MAX_WORDS;

    printWordFrequencies(wordFrequencies, numWords);

    return 0;
}