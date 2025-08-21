//Falcon-180B DATASET v1.0 Category: Text processing ; Style: happy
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

int compareWords(const void *a, const void *b) {
    const WordCount *word1 = a;
    const WordCount *word2 = b;
    return strcmp(word1->word, word2->word);
}

void printTopWords(WordCount *wordCounts, int numWords) {
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);
    printf("Top %d words:\n", numWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    char line[MAX_WORD_LENGTH];
    WordCount wordCounts[MAX_WORDS] = {{0}};
    int numWords = 0;

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int index = 0;
            while (index < numWords && strcmp(wordCounts[index].word, word)!= 0) {
                index++;
            }
            if (index == numWords) {
                if (numWords >= MAX_WORDS) {
                    printf("Too many words, ignoring '%s'\n", word);
                } else {
                    strcpy(wordCounts[numWords].word, word);
                    numWords++;
                }
            } else {
                wordCounts[index].count++;
            }
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);
    printTopWords(wordCounts, numWords);

    return 0;
}