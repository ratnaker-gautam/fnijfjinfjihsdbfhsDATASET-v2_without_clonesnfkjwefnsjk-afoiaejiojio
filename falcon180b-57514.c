//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: Linus Torvalds
// C Cat Language Translator
// Written in Linus Torvalds style

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    char translation[MAX_WORD_LEN];
} Word;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s [input_file]\n", argv[0]);
        return 1;
    }

    FILE *fp;
    char line[1000];
    int num_words = 0;
    Word words[MAX_WORDS];

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *word = strtok(line, " ");
        while (word!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Error: Too many words in input file.\n");
                return 1;
            }

            strcpy(words[num_words].word, word);
            strcpy(words[num_words].translation, "");
            num_words++;

            word = strtok(NULL, " ");
        }
    }

    fclose(fp);

    printf("Enter translations for each word:\n");
    for (int i = 0; i < num_words; i++) {
        printf("Word %d: %s\n", i + 1, words[i].word);
        scanf("%s", words[i].translation);
    }

    fp = fopen(argv[1], "w");
    if (fp == NULL) {
        printf("Error: Could not open file %s for writing.\n", argv[1]);
        return 1;
    }

    for (int i = 0; i < num_words; i++) {
        fprintf(fp, "%s %s\n", words[i].word, words[i].translation);
    }

    fclose(fp);
    printf("Translations saved to file %s\n", argv[1]);

    return 0;
}