//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: systematic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORDS 5000
#define WORD_LENGTH 100

typedef struct {
    char word[WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *word1 = (WordFrequency *)a;
    WordFrequency *word2 = (WordFrequency *)b;

    return strcmp(word1->word, word2->word);
}

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_WORDS * WORD_LENGTH];
    WordFrequency words[MAX_WORDS];
    int numWords = 0;
    int i;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORDS * WORD_LENGTH, file)!= NULL) {
        char *word = strtok(line, ",.!?;:\"'");

        while (word!= NULL) {
            for (i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].frequency++;
                    break;
                }
            }

            if (i == numWords) {
                if (numWords == MAX_WORDS) {
                    printf("Maximum number of words reached.\n");
                    exit(1);
                }

                strncpy(words[numWords].word, word, WORD_LENGTH - 1);
                words[numWords].word[WORD_LENGTH - 1] = '\0';
                words[numWords].frequency = 1;
                numWords++;
            }

            word = strtok(NULL, ",.!?;:\"'");
        }
    }

    fclose(file);

    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    printf("Word\tFrequency\n");

    for (i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].frequency);
    }

    return 0;
}