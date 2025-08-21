//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: Cryptic
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 30

typedef struct {
    char word[MAX_WORD_LENGTH+1];
    int count;
} WordCount;

void readWords(FILE *file, WordCount words[]) {
    char line[MAX_WORD_LENGTH+1];
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *word = strtok(line, ",.!?;:\"'()[]{}<>");
        while (word!= NULL) {
            int i;
            for (i=0; i<strlen(word); i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                }
            }
            int j;
            for (j=0; j<MAX_WORDS; j++) {
                if (strcmp(words[j].word, word) == 0) {
                    words[j].count++;
                    break;
                }
            }
            if (j == MAX_WORDS) {
                strcpy(words[j].word, word);
                words[j].count = 1;
            }
            word = strtok(NULL, ",.!?;:\"'()[]{}<>");
        }
    }
}

void printWords(WordCount words[], int numWords) {
    int i;
    for (i=0; i<numWords; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }
    WordCount words[MAX_WORDS];
    readWords(file, words);
    fclose(file);
    int numWords = 0;
    for (int i=0; i<MAX_WORDS; i++) {
        if (words[i].count > 0) {
            numWords++;
        }
    }
    printf("Total words: %d\n", numWords);
    printWords(words, numWords);
    return 0;
}