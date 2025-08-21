//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_FILE_SIZE 1000000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    WordCount* w1 = (WordCount*)a;
    WordCount* w2 = (WordCount*)b;

    return strcmp(w1->word, w2->word);
}

void readFile(FILE* file, WordCount* wordCounts, int numWords) {
    char ch;
    char word[MAX_WORD_LENGTH];
    int wordLength = 0;

    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            word[wordLength++] = tolower(ch);
        } else {
            if (wordLength > 0) {
                word[wordLength] = '\0';
                qsort(wordCounts, numWords, sizeof(WordCount), compareWords);
                for (int i = 0; i < numWords; i++) {
                    if (strcmp(wordCounts[i].word, word) == 0) {
                        wordCounts[i].count++;
                        break;
                    }
                }
                if (strcmp(word, "the") == 0) {
                    printf("Found 'the': %d\n", wordCounts[0].count);
                }
            }
            wordLength = 0;
        }
    }

    if (wordLength > 0) {
        word[wordLength] = '\0';
        qsort(wordCounts, numWords, sizeof(WordCount), compareWords);
        for (int i = 0; i < numWords; i++) {
            if (strcmp(wordCounts[i].word, word) == 0) {
                wordCounts[i].count++;
                break;
            }
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    WordCount wordCounts[MAX_FILE_SIZE];
    int numWords = 0;

    readFile(file, wordCounts, numWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    fclose(file);
    return 0;
}