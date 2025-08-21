//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define WORD_SIZE 20

typedef struct {
    char word[WORD_SIZE];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", filename);
        return 1;
    }

    char line[1000];
    char word[WORD_SIZE];
    WordCount *word_counts = malloc(MAX_WORDS * sizeof(WordCount));
    int num_words = 0;

    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *token = strtok(line, ",.!?-");
        while (token!= NULL) {
            strcpy(word, token);
            token = strtok(NULL, ",.!?-");

            int i;
            for (i = 0; i < num_words; i++) {
                if (strcmp(word, word_counts[i].word) == 0) {
                    word_counts[i].count++;
                    break;
                }
            }

            if (i == num_words) {
                num_words++;
                if (num_words >= MAX_WORDS) {
                    printf("Error: too many words\n");
                    free(word_counts);
                    fclose(fp);
                    return 1;
                }
                strcpy(word_counts[num_words-1].word, word);
                word_counts[num_words-1].count = 1;
            }
        }
    }

    if (num_words == 0) {
        printf("Error: no words found\n");
        free(word_counts);
        fclose(fp);
        return 1;
    }

    printf("Word count:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s %d\n", word_counts[i].word, word_counts[i].count);
    }

    free(word_counts);
    fclose(fp);
    return 0;
}