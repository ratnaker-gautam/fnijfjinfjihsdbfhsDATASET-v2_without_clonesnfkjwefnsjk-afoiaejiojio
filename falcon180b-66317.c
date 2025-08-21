//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: medieval
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    int word_count = 0;
    WordCount words[MAX_WORDS];
    int i = 0;
    int j = 0;

    if (argc < 2) {
        printf("Please provide a file name as an argument.\n");
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error: Could not open file %s.\n", argv[1]);
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, ",.?!;:");

        while (token!= NULL) {
            int k = 0;

            while (isalnum(token[k]) && k < MAX_WORD_LENGTH) {
                word[k] = tolower(token[k]);
                k++;
            }

            word[k] = '\0';

            for (int l = 0; l < i; l++) {
                if (strcmp(words[l].word, word) == 0) {
                    words[l].count++;
                    break;
                }
            }

            if (j < MAX_WORDS - 1) {
                strcpy(words[j].word, word);
                words[j].count = 1;
                j++;
            }

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    printf("Total number of words: %d\n", word_count);

    for (int k = 0; k < i; k++) {
        printf("%s: %d\n", words[k].word, words[k].count);
    }

    return 0;
}