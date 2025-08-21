//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    char translation[MAX_WORD_LEN];
} WordPair;

int main() {
    char input_file[50] = "input.txt";
    char output_file[50] = "output.txt";
    FILE *input_fp, *output_fp;
    char line[100];
    int num_words = 0;
    WordPair words[MAX_WORDS];

    // Open input file
    input_fp = fopen(input_file, "r");
    if (input_fp == NULL) {
        printf("Error: could not open input file.\n");
        exit(1);
    }

    // Read input file and store words
    while (fgets(line, sizeof(line), input_fp)!= NULL) {
        char *word = strtok(line, " ");
        while (word!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Error: too many words.\n");
                exit(1);
            }
            strcpy(words[num_words].word, word);
            num_words++;
            word = strtok(NULL, " ");
        }
    }

    // Translate words
    for (int i = 0; i < num_words; i++) {
        strcpy(words[i].translation, "cat");
    }

    // Open output file
    output_fp = fopen(output_file, "w");
    if (output_fp == NULL) {
        printf("Error: could not open output file.\n");
        exit(1);
    }

    // Write output file
    for (int i = 0; i < num_words; i++) {
        fprintf(output_fp, "%s %s\n", words[i].word, words[i].translation);
    }

    // Close files
    fclose(input_fp);
    fclose(output_fp);

    printf("Translation completed successfully.\n");
    return 0;
}