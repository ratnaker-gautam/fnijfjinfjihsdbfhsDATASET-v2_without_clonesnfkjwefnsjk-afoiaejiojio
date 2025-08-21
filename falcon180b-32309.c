//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: introspective
#include <stdio.h>
#include <ctype.h>
#include <stdbool.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 1000

struct Word {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char *word;
    int numWords = 0;
    int totalWords = 0;
    struct Word words[MAX_NUM_WORDS];

    if ((file = fopen("input.txt", "r")) == NULL) {
        printf("Error: Cannot open input file.\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        numWords = 0;
        totalWords += 1;

        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            if (numWords >= MAX_NUM_WORDS) {
                printf("Error: Too many words.\n");
                return 1;
            }

            strcpy(words[numWords].word, word);
            words[numWords].count = 1;
            numWords += 1;

            if (strlen(word) > MAX_WORD_LENGTH) {
                printf("Error: Word too long.\n");
                return 1;
            }

            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    printf("Number of words: %d\n", totalWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}