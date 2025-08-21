//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

void read_file(FILE* file, Word words[MAX_WORDS]) {
    char ch;
    int i = 0;

    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            words[i].word[0] = tolower(ch);
            words[i].count = 1;
            i++;
        }
    }
}

void generate_word_cloud(Word words[MAX_WORDS], int num_words, FILE* output) {
    int max_count = 0;
    for (int i = 0; i < num_words; i++) {
        if (words[i].count > max_count) {
            max_count = words[i].count;
        }
    }

    for (int i = 0; i < num_words; i++) {
        for (int j = 0; j < words[i].count * MAX_WORD_LENGTH / max_count; j++) {
            fprintf(output, "%c", words[i].word[j]);
        }
        fprintf(output, "\n");
    }
}

int main(int argc, char* argv[]) {
    if (argc!= 3) {
        printf("Usage: %s input_file output_file\n", argv[0]);
        return 1;
    }

    FILE* input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    FILE* output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error opening output file.\n");
        fclose(input_file);
        return 1;
    }

    Word words[MAX_WORDS];
    read_file(input_file, words);
    generate_word_cloud(words, MAX_WORDS, output_file);

    fclose(input_file);
    fclose(output_file);

    return 0;
}