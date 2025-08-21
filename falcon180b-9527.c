//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

void read_file(FILE* file, WordFrequency* words, int* num_words) {
    char line[MAX_WORD_LENGTH];
    char* word;
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int i;
            for (i = 0; i < *num_words; ++i) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].frequency++;
                    break;
                }
            }
            if (i == *num_words) {
                if (*num_words >= MAX_WORDS) {
                    fprintf(stderr, "Error: Too many words.\n");
                    exit(1);
                }
                strncpy(words[*num_words].word, word, MAX_WORD_LENGTH);
                words[*num_words].frequency = 1;
                ++(*num_words);
            }
            word = strtok(NULL, ",.?!;:");
        }
    }
}

void write_file(FILE* file, WordFrequency* words, int num_words) {
    fprintf(file, "Word\tFrequency\n");
    for (int i = 0; i < num_words; ++i) {
        fprintf(file, "%s\t%d\n", words[i].word, words[i].frequency);
    }
}

int main(int argc, char** argv) {
    if (argc!= 3) {
        fprintf(stderr, "Usage: %s input_file output_file\n", argv[0]);
        return 1;
    }
    FILE* input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        fprintf(stderr, "Error: Could not open input file.\n");
        return 1;
    }
    FILE* output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        fprintf(stderr, "Error: Could not open output file.\n");
        fclose(input_file);
        return 1;
    }
    WordFrequency words[MAX_WORDS];
    int num_words = 0;
    read_file(input_file, words, &num_words);
    fclose(input_file);
    write_file(output_file, words, num_words);
    fclose(output_file);
    return 0;
}