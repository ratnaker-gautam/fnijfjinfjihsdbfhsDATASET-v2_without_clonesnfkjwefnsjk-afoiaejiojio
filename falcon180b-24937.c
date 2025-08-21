//Falcon-180B DATASET v1.0 Category: Email Client ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *file;
    char line[1000];
    char *word;
    WordCount counts[MAX_WORDS];
    int numWords = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            for (int i = 0; i < numWords; i++) {
                if (strcmp(counts[i].word, word) == 0) {
                    counts[i].count++;
                    break;
                }
            }
            if (numWords >= MAX_WORDS) {
                printf("Error: Too many unique words (max %d).\n", MAX_WORDS);
                fclose(file);
                return 1;
            }
            strcpy(counts[numWords].word, word);
            counts[numWords].count = 1;
            numWords++;
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    printf("Word\tCount\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", counts[i].word, counts[i].count);
    }

    return 0;
}