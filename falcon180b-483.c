//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: Claude Shannon
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *)a;
    WordFrequency *wordB = (WordFrequency *)b;

    return strcmp(wordA->word, wordB->word);
}

void printWordFrequencies(WordFrequency *wordFrequencies, int numWords) {
    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }
}

int main() {
    FILE *file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    char line[1024];
    WordFrequency wordFrequencies[MAX_NUM_WORDS];
    int numWords = 0;

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *word = strtok(line, ",.!?;:");

        while (word!= NULL) {
            int wordLength = strlen(word);

            if (wordLength > MAX_WORD_LENGTH) {
                wordLength = MAX_WORD_LENGTH;
            }

            for (int i = 0; i < wordLength; i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                }
            }

            int index = 0;

            while (index < numWords && strcmp(wordFrequencies[index].word, word)!= 0) {
                index++;
            }

            if (index == numWords) {
                if (numWords == MAX_NUM_WORDS) {
                    printf("Maximum number of words reached.\n");
                    break;
                }

                strcpy(wordFrequencies[numWords].word, word);
                wordFrequencies[numWords].frequency = 1;
                numWords++;
            } else {
                wordFrequencies[index].frequency++;
            }

            word = strtok(NULL, ",.!?;:");
        }
    }

    fclose(file);

    printWordFrequencies(wordFrequencies, numWords);

    return 0;
}