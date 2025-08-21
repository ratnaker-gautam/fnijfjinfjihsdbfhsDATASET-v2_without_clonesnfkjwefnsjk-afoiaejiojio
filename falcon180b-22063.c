//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: thoughtful
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;

    if (wordA->count > wordB->count) {
        return -1;
    } else if (wordA->count < wordB->count) {
        return 1;
    } else {
        return 0;
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    char line[512];
    WordCount words[MAX_WORDS];
    int numWords = 0;

    while (fgets(line, sizeof(line), file)!= NULL) {
        int i = 0;
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Error: too many words in file\n");
                fclose(file);
                return 1;
            }

            char *p = word;
            while (*p!= '\0') {
                if (!isalpha(*p)) {
                    *p = '\0';
                }
                p++;
            }

            if (strlen(word) > MAX_WORD_LENGTH) {
                printf("Error: word too long: %s\n", word);
                fclose(file);
                return 1;
            }

            strcpy(words[numWords].word, word);
            words[numWords].count = 0;
            numWords++;

            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    qsort(words, numWords, sizeof(WordCount), compareWords);

    printf("Word Count:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}