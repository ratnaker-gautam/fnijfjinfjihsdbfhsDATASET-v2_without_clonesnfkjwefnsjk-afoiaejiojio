//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *)a;
    WordFrequency *wordB = (WordFrequency *)b;

    if(wordA->frequency > wordB->frequency) {
        return -1;
    } else if(wordA->frequency < wordB->frequency) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    FILE *inputFile;
    char inputLine[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordFrequency words[MAX_WORDS];
    int numWords = 0;
    int i, j, k, wordLen;

    inputFile = fopen("input.txt", "r");
    if(inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while(fgets(inputLine, MAX_WORD_LENGTH, inputFile)!= NULL) {
        i = 0;
        while(inputLine[i]!= '\0') {
            if(isalpha(inputLine[i])) {
                wordLen = 0;
                while(isalpha(inputLine[i])) {
                    word[wordLen++] = tolower(inputLine[i]);
                    i++;
                }
                word[wordLen] = '\0';

                for(j = 0; j < numWords; j++) {
                    if(strcmp(word, words[j].word) == 0) {
                        words[j].frequency++;
                        break;
                    }
                }

                if(j == numWords) {
                    strcpy(words[numWords].word, word);
                    words[numWords].frequency = 1;
                    numWords++;
                }
            }
            i++;
        }
    }

    fclose(inputFile);

    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    for(i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }

    return 0;
}