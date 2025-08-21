//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file_path>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open file '%s'.\n", argv[1]);
        return 1;
    }

    char line[MAX_WORD_LENGTH];
    WordCount words[MAX_WORDS];
    int num_words = 0;

    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        char *word = strtok(line, " ");
        while (word!= NULL) {
            num_words++;
            if (num_words >= MAX_WORDS) {
                printf("Error: Maximum number of words reached.\n");
                return 1;
            }

            int i;
            for (i = 0; i < num_words - 1; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    break;
                }
            }

            if (i == num_words - 1) {
                strcpy(words[num_words - 1].word, word);
                words[num_words - 1].count = 1;
            }

            word = strtok(NULL, " ");
        }
    }

    fclose(fp);

    printf("Word\tCount\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}