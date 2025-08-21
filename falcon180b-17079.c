//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

struct word {
    char word[MAX_WORD_LEN];
    int count;
};

void add_word(struct word *words, int num_words, char *word) {
    int i;
    for (i = 0; i < num_words; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }
    strcpy(words[num_words].word, word);
    words[num_words].count = 1;
    num_words++;
}

void print_words(struct word *words, int num_words) {
    int i;
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    char *filename = "input.txt";
    char *output_filename = "output.txt";
    FILE *input_file, *output_file;
    char line[MAX_WORD_LEN];
    struct word words[MAX_WORDS];
    int num_words = 0;

    input_file = fopen(filename, "r");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    output_file = fopen(output_filename, "w");
    if (output_file == NULL) {
        printf("Error: Could not open output file.\n");
        fclose(input_file);
        return 1;
    }

    while (fgets(line, MAX_WORD_LEN, input_file)!= NULL) {
        char *word = strtok(line, " ");
        while (word!= NULL) {
            add_word(words, num_words, word);
            word = strtok(NULL, " ");
        }
    }

    fclose(input_file);
    fclose(output_file);

    print_words(words, num_words);

    return 0;
}