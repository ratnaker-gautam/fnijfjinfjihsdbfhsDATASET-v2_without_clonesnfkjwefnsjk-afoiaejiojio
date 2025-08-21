//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int compareWords(const void *a, const void *b) {
    Word *w1 = (Word *)a;
    Word *w2 = (Word *)b;
    return strcmp(w1->word, w2->word);
}

void readWords(Word words[], FILE *file) {
    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, file)) {
        char *word = strtok(line, " \n\t\r\f\v\a");
        while (word!= NULL) {
            int i;
            for (i = 0; i < strlen(word); i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                    break;
                }
            }
            int j;
            for (j = 0; j < MAX_WORDS; j++) {
                if (strcmp(words[j].word, word) == 0) {
                    words[j].count++;
                    break;
                }
            }
            if (j == MAX_WORDS) {
                if (i == strlen(word)) {
                    strncpy(words[j].word, word, MAX_WORD_LENGTH);
                    words[j].count = 1;
                } else {
                    strncpy(words[j].word, word, i);
                    words[j].count = 1;
                }
                j++;
            }
            word = strtok(NULL, " \n\t\r\f\v\a");
        }
    }
}

void printWords(Word words[], int count) {
    qsort(words, count, sizeof(Word), compareWords);
    printf("Word\tCount\n");
    for (int i = 0; i < count; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }
    Word words[MAX_WORDS];
    readWords(words, file);
    printWords(words, MAX_WORDS);
    fclose(file);
    return 0;
}