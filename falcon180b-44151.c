//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_SIZE 100
#define MAX_SENTENCE_SIZE 1000

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;

    return strcmp(wordA->word, wordB->word);
}

void countWords(char *sentence, WordCount *wordCounts, int numWords) {
    int i, j;

    for (i = 0; i < strlen(sentence); i++) {
        if (isalpha(sentence[i])) {
            for (j = 0; j < numWords; j++) {
                if (strcasecmp(sentence + i, wordCounts[j].word) == 0) {
                    wordCounts[j].count++;
                    break;
                }
            }

            if (j == numWords) {
                strcpy(wordCounts[numWords - 1].word, sentence + i);
                wordCounts[numWords - 1].count++;
                numWords++;
            }
        }
    }
}

int main() {
    FILE *file;
    char line[MAX_SENTENCE_SIZE];
    char *sentence;
    char delimiter[] = ",.?!;:";
    int numWords = 0;
    WordCount wordCounts[MAX_WORD_SIZE];

    memset(wordCounts, 0, sizeof(wordCounts));

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        sentence = strtok(line, delimiter);

        while (sentence!= NULL) {
            countWords(sentence, wordCounts, numWords);

            sentence = strtok(NULL, delimiter);
        }
    }

    fclose(file);

    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    printf("Word\tCount\n");

    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}