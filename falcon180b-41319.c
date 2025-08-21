//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;

    return strcmp(wordA->word, wordB->word);
}

int main(int argc, char **argv) {
    FILE *file;
    char *line = NULL;
    size_t len = 0;
    ssize_t read;
    WordCount words[MAX_WORDS];
    int numWords = 0;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        return 1;
    }

    while ((read = getline(&line, &len, file))!= -1) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int i;
            for (i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == numWords) {
                if (numWords == MAX_WORDS) {
                    printf("Error: maximum number of words exceeded\n");
                    return 1;
                }
                strncpy(words[numWords].word, word, MAX_WORD_LENGTH - 1);
                words[numWords].word[MAX_WORD_LENGTH - 1] = '\0';
                words[numWords].count = 1;
                numWords++;
            }
            word = strtok(NULL, ",.?!;:");
        }
    }

    qsort(words, numWords, sizeof(WordCount), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    free(line);
    fclose(file);

    return 0;
}