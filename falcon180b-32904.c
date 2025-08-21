//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int cmp(const void* a, const void* b) {
    WordCount* c = (WordCount*)a;
    WordCount* d = (WordCount*)b;
    return strcmp(c->word, d->word);
}

int main(int argc, char* argv[]) {
    FILE* file;
    char line[1024];
    char word[MAX_WORD_LENGTH];
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        char* p = line;
        while (*p) {
            if (isalpha(*p)) {
                strcpy(word, p);
                p += strlen(p);
                while (*p && isalpha(*p)) p++;
                word[strlen(word) - 1] = '\0';
                for (i = 0; i < numWords; i++) {
                    if (strcmp(words[i].word, word) == 0) {
                        words[i].count++;
                        break;
                    }
                }
                if (i == numWords) {
                    strcpy(words[numWords].word, word);
                    words[numWords].count = 1;
                    numWords++;
                    if (numWords == MAX_WORDS) break;
                }
            } else {
                p++;
            }
        }
    }

    fclose(file);

    qsort(words, numWords, sizeof(WordCount), cmp);

    printf("Word\tCount\n");
    for (i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}