//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file '%s'.\n", argv[1]);
        return 1;
    }

    WordCount words[MAX_NUM_WORDS];
    int numWords = 0;
    char line[1024];

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *word = strtok(line, ",.!?;:\"'");
        while (word!= NULL) {
            int i;
            for (i = 0; i < numWords; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == numWords) {
                if (numWords >= MAX_NUM_WORDS) {
                    printf("Error: Too many unique words in file.\n");
                    fclose(file);
                    return 1;
                }
                strncpy(words[numWords].word, word, MAX_WORD_LENGTH);
                words[numWords].count = 1;
                numWords++;
            }
            word = strtok(NULL, ",.!?;:\"'");
        }
    }

    fclose(file);

    if (numWords == 0) {
        printf("Error: File is empty or contains no words.\n");
        return 1;
    }

    printf("Word Count:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}