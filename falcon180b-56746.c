//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 30

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void readWords(FILE *fp, WordCount *words) {
    char line[100];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            int len = strlen(token);
            if (len > 0 && len <= MAX_WORD_LEN) {
                for (int i = 0; i < len; i++) {
                    if (!isalpha(token[i])) {
                        token[i] = tolower(token[i]);
                    }
                }
                strcpy(words->word, token);
                words->count++;
                words++;
            }
            token = strtok(NULL, ",.?!;:");
        }
    }
}

void writeWords(FILE *fp, WordCount *words) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            fprintf(fp, "%s %d\n", words[i].word, words[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s input_file output_file\n", argv[0]);
        return 1;
    }

    FILE *input_fp = fopen(argv[1], "r");
    if (input_fp == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    FILE *output_fp = fopen(argv[2], "w");
    if (output_fp == NULL) {
        printf("Error opening output file.\n");
        fclose(input_fp);
        return 1;
    }

    WordCount words[MAX_WORDS];
    readWords(input_fp, words);

    fclose(input_fp);
    fclose(output_fp);

    return 0;
}