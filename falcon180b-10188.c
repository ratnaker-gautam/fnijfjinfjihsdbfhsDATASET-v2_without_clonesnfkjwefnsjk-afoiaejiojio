//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

char *words[MAX_WORDS];
int num_words;

void add_word(char *word) {
    if (num_words >= MAX_WORDS) {
        printf("Error: Too many words.\n");
        exit(1);
    }
    words[num_words++] = strdup(word);
}

void translate(char *input_file, char *output_file) {
    FILE *input = fopen(input_file, "r");
    if (input == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }
    FILE *output = fopen(output_file, "w");
    if (output == NULL) {
        printf("Error: Could not open output file.\n");
        exit(1);
    }
    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, input)!= NULL) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int i;
            for (i = 0; i < num_words; i++) {
                if (strcmp(word, words[i]) == 0) {
                    fprintf(output, "Alien: %s\n", words[i]);
                    break;
                }
            }
            if (i == num_words) {
                fprintf(output, "Unknown: %s\n", word);
            }
            word = strtok(NULL, ",.?!;:");
        }
    }
    fclose(input);
    fclose(output);
}

int main(int argc, char *argv[]) {
    if (argc!= 4) {
        printf("Usage: %s input_file output_file\n", argv[0]);
        exit(1);
    }
    char *input_file = argv[1];
    char *output_file = argv[2];
    num_words = 0;
    add_word("hello");
    add_word("world");
    add_word("goodbye");
    add_word("how");
    add_word("are");
    add_word("you");
    translate(input_file, output_file);
    return 0;
}