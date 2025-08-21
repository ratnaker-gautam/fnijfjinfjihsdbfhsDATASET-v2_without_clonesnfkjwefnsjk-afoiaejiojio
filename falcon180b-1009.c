//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} Word;

void read_words(char *filename, Word *words) {
    FILE *fp;
    char line[100];
    int i = 0;

    fp = fopen(filename, "r");

    if (fp == NULL) {
        printf("Error: Could not open file %s\n", filename);
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *word = strtok(line, ",.?!;:");

        while (word!= NULL) {
            if (i >= MAX_WORDS) {
                printf("Error: Too many words in file\n");
                exit(1);
            }

            strcpy(words[i].word, word);
            words[i].count = 0;
            i++;

            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(fp);
}

void translate(Word *words, int num_words) {
    printf("Translating...\n");

    char output_filename[50];
    strcpy(output_filename, "output.txt");

    FILE *fp_out;
    fp_out = fopen(output_filename, "w");

    if (fp_out == NULL) {
        printf("Error: Could not create output file %s\n", output_filename);
        exit(1);
    }

    for (int i = 0; i < num_words; i++) {
        if (strlen(words[i].word) > 0) {
            printf("Translating %s...\n", words[i].word);

            char *translated_word = "Alien Language";

            fprintf(fp_out, "%s ", translated_word);
            words[i].count++;
        }
    }

    fclose(fp_out);
}

void print_word_counts(Word *words, int num_words) {
    printf("\nWord Counts:\n");

    for (int i = 0; i < num_words; i++) {
        if (strlen(words[i].word) > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    Word words[MAX_WORDS];

    read_words(argv[1], words);
    translate(words, MAX_WORDS);
    print_word_counts(words, MAX_WORDS);

    return 0;
}