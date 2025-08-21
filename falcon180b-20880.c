//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 30

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

int compareWords(const void *a, const void *b) {
    Word *wordA = (Word *)a;
    Word *wordB = (Word *)b;
    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    char line[1000];
    int numWords = 0;

    while (fgets(line, sizeof(line), file)!= NULL) {
        int lineLength = strlen(line);
        char *wordStart = line;
        int wordLength = 0;

        while (wordLength < MAX_WORD_LENGTH && lineLength > 0) {
            if (isalpha(line[wordLength])) {
                wordLength++;
            } else {
                line[wordLength] = '\0';
                Word newWord = {.word = wordStart,.length = wordLength };
                numWords++;
                qsort(&newWord, numWords, sizeof(Word), compareWords);
            }
            wordStart += wordLength;
            lineLength -= wordLength;
        }
    }

    fclose(file);

    if (numWords == 0) {
        printf("No words found in input file.\n");
        return 1;
    }

    printf("Enter the number of words to print:\n");
    int numWordsToPrint;
    scanf("%d", &numWordsToPrint);

    Word *sortedWords = (Word *)malloc(numWords * sizeof(Word));
    memcpy(sortedWords, &sortedWords[0], numWords * sizeof(Word));

    for (int i = 0; i < numWordsToPrint && i < numWords; i++) {
        printf("%s\n", sortedWords[i].word);
    }

    free(sortedWords);
    return 0;
}