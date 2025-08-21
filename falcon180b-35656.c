//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main(int argc, char *argv[]) {
    FILE *input_file;
    char line[MAX_WORD_LENGTH];
    struct word_count word_counts[MAX_WORDS];
    int num_words = 0;

    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        fprintf(stderr, "Error: could not open input file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), input_file)) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int i;
            for (i = 0; i < num_words; i++) {
                if (strcmp(word_counts[i].word, word) == 0) {
                    word_counts[i].count++;
                    break;
                }
            }
            if (i == num_words) {
                if (num_words >= MAX_WORDS) {
                    fprintf(stderr, "Error: too many unique words in input file.\n");
                    exit(1);
                }
                strcpy(word_counts[num_words].word, word);
                word_counts[num_words].count = 1;
                num_words++;
            }
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(input_file);

    printf("Word\t\tCount\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s\t\t%d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}