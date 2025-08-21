//Falcon-180B DATASET v1.0 Category: File handling ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_LINE_LENGTH];
    int count;
} Word;

void read_file(FILE *file, Word *words) {
    char line[MAX_LINE_LENGTH];
    char *token;
    int i = 0;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        token = strtok(line, " ");
        while (token!= NULL) {
            if (i < MAX_WORDS - 1) {
                strcpy(words[i].word, token);
                words[i].count = 1;
                i++;
            } else {
                printf("Error: Maximum number of words reached.\n");
                exit(1);
            }
            token = strtok(NULL, " ");
        }
    }
}

void write_file(FILE *file, Word *words, int num_words) {
    for (int i = 0; i < num_words; i++) {
        if (words[i].count > 0) {
            fprintf(file, "%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main() {
    FILE *input_file, *output_file;
    Word words[MAX_WORDS];
    int num_words = 0;

    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    read_file(input_file, words);
    fclose(input_file);

    output_file = fopen("output.txt", "w");
    if (output_file == NULL) {
        printf("Error: Could not open output file.\n");
        exit(1);
    }

    write_file(output_file, words, num_words);
    fclose(output_file);

    return 0;
}