//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int score;
} WordScore;

int compare(const void *a, const void *b) {
    WordScore *wordA = (WordScore *)a;
    WordScore *wordB = (WordScore *)b;

    if (wordA->score > wordB->score) {
        return -1;
    } else if (wordA->score < wordB->score) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    FILE *inputFile;
    char sentence[MAX_SENTENCE_LENGTH];
    char word[MAX_WORD_LENGTH];
    int numWords = 0;
    int i, j;
    WordScore words[MAX_WORDS];

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(sentence, MAX_SENTENCE_LENGTH, inputFile)!= NULL) {
        numWords = 0;
        for (i = 0; i < strlen(sentence); i++) {
            if (isspace(sentence[i])) {
                word[numWords] = '\0';
                numWords++;
            } else {
                strncat(word, &sentence[i], 1);
            }
        }
        word[numWords] = '\0';

        for (i = 0; i < numWords; i++) {
            for (j = 0; j < strlen(word); j++) {
                if (isalpha(word[j])) {
                    word[j] = tolower(word[j]);
                }
            }
            strcpy(words[i].word, word);
            words[i].score = 0;
        }

        qsort(words, numWords, sizeof(WordScore), compare);

        for (i = 0; i < numWords; i++) {
            if (words[i].score > 0) {
                printf("%s (%d)\n", words[i].word, words[i].score);
            }
        }
    }

    fclose(inputFile);

    return 0;
}