//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

struct word {
    char word[MAX_WORD_LENGTH];
    int count;
};

void read_file(FILE *file, struct word *words) {
    char line[MAX_WORD_LENGTH];
    int i = 0;

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        int len = strlen(line);
        if (i >= MAX_WORDS) {
            printf("Error: too many words\n");
            exit(1);
        }
        strcpy(words[i].word, line);
        words[i].count = 1;
        i++;
    }
}

void translate(struct word *words, int num_words) {
    for (int i = 0; i < num_words; i++) {
        if (strcmp(words[i].word, "hello") == 0) {
            strcpy(words[i].word, "greetings");
        } else if (strcmp(words[i].word, "world") == 0) {
            strcpy(words[i].word, "universe");
        }
    }
}

void write_file(FILE *file, struct word *words, int num_words) {
    for (int i = 0; i < num_words; i++) {
        if (words[i].count > 0) {
            fprintf(file, "%s %d\n", words[i].word, words[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s input_file output_file\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error: could not open input file\n");
        return 1;
    }

    FILE *output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error: could not open output file\n");
        fclose(input_file);
        return 1;
    }

    struct word words[MAX_WORDS];
    int num_words = 0;

    read_file(input_file, words);
    translate(words, num_words);
    write_file(output_file, words, num_words);

    fclose(input_file);
    fclose(output_file);

    return 0;
}