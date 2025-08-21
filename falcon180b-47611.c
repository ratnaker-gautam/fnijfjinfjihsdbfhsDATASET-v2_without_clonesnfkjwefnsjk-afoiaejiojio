//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

struct word {
    char word[MAX_WORD_LENGTH];
    int count;
};

struct word words[MAX_WORDS];
int num_words = 0;

void add_word(char* word) {
    int i;
    for (i = 0; i < num_words; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }
    if (num_words == MAX_WORDS) {
        printf("Error: Too many words.\n");
        exit(1);
    }
    strcpy(words[num_words].word, word);
    words[num_words].count = 1;
    num_words++;
}

void check_spelling(FILE* file) {
    char word[MAX_WORD_LENGTH];
    int i, j;
    char c;
    while ((c = fgetc(file))!= EOF) {
        if (isalpha(c)) {
            i = 0;
            while (isalpha(c = fgetc(file))) {
                word[i++] = tolower(c);
                if (i == MAX_WORD_LENGTH) {
                    printf("Error: Word too long.\n");
                    exit(1);
                }
            }
            word[i] = '\0';
            add_word(word);
        }
    }
}

void print_misspelled_words(FILE* out) {
    int i;
    for (i = 0; i < num_words; i++) {
        if (words[i].count == 1) {
            fprintf(out, "Misspelled word: %s\n", words[i].word);
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }
    FILE* input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }
    FILE* output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error: Could not open output file.\n");
        fclose(input_file);
        return 1;
    }
    check_spelling(input_file);
    fclose(input_file);
    print_misspelled_words(output_file);
    fclose(output_file);
    return 0;
}