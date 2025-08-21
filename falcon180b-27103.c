//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: medieval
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

int main(int argc, char *argv[]) {
    FILE *file;
    char buffer[1024];
    char *word;
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i;

    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        exit(1);
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        exit(1);
    }

    while (fgets(buffer, sizeof(buffer), file)!= NULL) {
        char *ptr = buffer;
        while ((word = strtok(ptr, " \n\t.,!?;:\"'"))!= NULL) {
            numWords++;
            if (numWords >= MAX_WORDS) {
                printf("Error: too many words in file\n");
                exit(1);
            }
            for (i = 0; i < numWords - 1; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == numWords - 1) {
                strcpy(words[numWords - 1].word, word);
                words[numWords - 1].count = 1;
            }
        }
    }

    fclose(file);

    printf("Word count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}