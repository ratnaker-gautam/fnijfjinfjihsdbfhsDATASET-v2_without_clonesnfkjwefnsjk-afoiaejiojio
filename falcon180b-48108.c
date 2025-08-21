//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000
#define NUM_OF_WORDS 1000

struct word {
    char word[MAX_WORD_LENGTH];
    int count;
};

struct word_list {
    struct word words[NUM_OF_WORDS];
    int num_of_words;
};

void init_word_list(struct word_list *word_list) {
    memset(word_list->words, 0, sizeof(struct word) * NUM_OF_WORDS);
    word_list->num_of_words = 0;
}

void add_word(struct word_list *word_list, char *word) {
    int i;
    for (i = 0; i < word_list->num_of_words; i++) {
        if (strcmp(word_list->words[i].word, word) == 0) {
            word_list->words[i].count++;
            return;
        }
    }
    if (word_list->num_of_words == NUM_OF_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        exit(1);
    }
    strcpy(word_list->words[word_list->num_of_words].word, word);
    word_list->words[word_list->num_of_words].count = 1;
    word_list->num_of_words++;
}

void print_word_list(struct word_list *word_list) {
    int i;
    for (i = 0; i < word_list->num_of_words; i++) {
        printf("%s %d\n", word_list->words[i].word, word_list->words[i].count);
    }
}

void translate_line(struct word_list *word_list, char *line) {
    char *word = strtok(line, " ");
    while (word!= NULL) {
        add_word(word_list, word);
        word = strtok(NULL, " ");
    }
}

int main(int argc, char *argv[]) {
    FILE *input_file;
    FILE *output_file;
    struct word_list word_list;
    init_word_list(&word_list);
    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: Input file not found.\n");
        exit(1);
    }
    output_file = fopen("output.txt", "w");
    if (output_file == NULL) {
        printf("Error: Output file not found.\n");
        exit(1);
    }
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        translate_line(&word_list, line);
    }
    fclose(input_file);
    fclose(output_file);
    print_word_list(&word_list);
    return 0;
}