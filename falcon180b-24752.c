//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} word_t;

word_t words[MAX_WORDS];
int num_words = 0;

void add_word(char *word) {
    int i;
    for (i = 0; i < num_words; i++) {
        if (strcmp(word, words[i].word) == 0) {
            words[i].frequency++;
            return;
        }
    }
    if (num_words >= MAX_WORDS) {
        printf("Error: Too many words.\n");
        exit(1);
    }
    strcpy(words[num_words].word, word);
    words[num_words].frequency = 1;
    num_words++;
}

void print_words() {
    int i;
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }
}

void translate(char *input_file, char *output_file) {
    FILE *input, *output;
    char line[MAX_WORD_LENGTH];
    char *word;
    int i;

    input = fopen(input_file, "r");
    if (input == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }
    output = fopen(output_file, "w");
    if (output == NULL) {
        printf("Error: Could not open output file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, input)!= NULL) {
        word = strtok(line, " ");
        while (word!= NULL) {
            i = 0;
            while (i < num_words && strcmp(word, words[i].word)!= 0) {
                i++;
            }
            if (i < num_words) {
                fprintf(output, "%s ", words[i].word);
            } else {
                fprintf(output, "%s ", word);
            }
            word = strtok(NULL, " ");
        }
        fprintf(output, "\n");
    }

    fclose(input);
    fclose(output);
}

int main(int argc, char *argv[]) {
    if (argc!= 4) {
        printf("Usage: %s input_file output_file\n", argv[0]);
        exit(1);
    }
    add_word("the");
    add_word("a");
    add_word("an");
    translate(argv[1], argv[2]);
    return 0;
}