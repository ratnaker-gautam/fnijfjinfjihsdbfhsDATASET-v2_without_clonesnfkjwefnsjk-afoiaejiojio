//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: peaceful
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000
#define MAX_NUM_WORDS 1000

typedef struct {
    char *word;
    int count;
} WordCount;

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    WordCount words[MAX_NUM_WORDS];
    int numWords = 0;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *word = strtok(line, ",.!?;:");
        while (word!= NULL) {
            if (numWords >= MAX_NUM_WORDS) {
                printf("Error: Maximum number of words reached.\n");
                fclose(file);
                return 1;
            }

            int i;
            for (i = 0; i < numWords; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    words[i].count++;
                    break;
                }
            }

            if (i == numWords) {
                words[numWords].word = strdup(word);
                words[numWords].count = 1;
                numWords++;
            }

            word = strtok(NULL, ",.!?;:");
        }
    }

    fclose(file);

    printf("Word count:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}