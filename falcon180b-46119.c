//Falcon-180B DATASET v1.0 Category: Text processing ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compare(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;

    if (wordA->count > wordB->count) {
        return -1;
    } else if (wordA->count < wordB->count) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    char input[1000000];
    char *word;
    char *delimiters = " \t\n\r\f\v.,!?;:\"'()[]{}<>";
    int numWords = 0;
    WordCount words[MAX_WORDS];

    printf("Enter text: ");
    fgets(input, sizeof(input), stdin);

    word = strtok(input, delimiters);
    while (word!= NULL) {
        numWords++;
        if (numWords == MAX_WORDS) {
            printf("Maximum number of words reached.\n");
            break;
        }

        int i;
        for (i = 0; i < numWords; i++) {
            if (strcmp(word, words[i].word) == 0) {
                words[i].count++;
                break;
            }
        }

        if (i == numWords) {
            strcpy(words[numWords - 1].word, word);
            words[numWords - 1].count = 1;
        }

        word = strtok(NULL, delimiters);
    }

    qsort(words, numWords, sizeof(WordCount), compare);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}