//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void readFile(FILE *file, WordCount words[MAX_WORDS]) {
    char line[100];
    char word[MAX_WORD_LENGTH];
    int i = 0;

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *p = line;
        while ((word[i] = tolower(*p))!= '\0') {
            if (isalpha(word[i])) {
                p++;
            } else {
                word[i] = '\0';
                i++;
            }
        }

        for (int j = 0; j < i; j++) {
            if (strlen(word) > MAX_WORD_LENGTH - 1) {
                word[MAX_WORD_LENGTH - 1] = '\0';
            }

            int found = 0;
            for (int k = 0; k < MAX_WORDS; k++) {
                if (strcmp(words[k].word, word) == 0) {
                    words[k].count++;
                    found = 1;
                    break;
                }
            }

            if (!found) {
                strcpy(words[i].word, word);
                words[i].count = 1;
                i++;
            }
        }
    }
}

void printWords(WordCount words[MAX_WORDS], int numWords) {
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    WordCount words[MAX_WORDS];
    readFile(file, words);
    fclose(file);

    int numWords = 0;
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i].word, "")!= 0) {
            numWords++;
        }
    }

    printf("Total words: %d\n", numWords);
    printWords(words, numWords);

    return 0;
}