//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char *english;
    char *cat;
} word_pair;

int main() {
    FILE *input_file, *output_file;
    word_pair words[MAX_WORDS];
    int num_words = 0;
    char line[MAX_WORD_LENGTH];
    char *token;

    // Open input file
    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: could not open input file.\n");
        exit(1);
    }

    // Read in word pairs
    while (fgets(line, MAX_WORD_LENGTH, input_file)!= NULL) {
        token = strtok(line, ",");
        if (token!= NULL) {
            words[num_words].english = strdup(token);
            token = strtok(NULL, ",");
            if (token!= NULL) {
                words[num_words].cat = strdup(token);
                num_words++;
            }
        }
    }

    // Close input file
    fclose(input_file);

    // Open output file
    output_file = fopen("output.txt", "w");
    if (output_file == NULL) {
        printf("Error: could not open output file.\n");
        exit(1);
    }

    // Write out word pairs
    for (int i = 0; i < num_words; i++) {
        fprintf(output_file, "%s,%s\n", words[i].english, words[i].cat);
    }

    // Close output file
    fclose(output_file);

    return 0;
}