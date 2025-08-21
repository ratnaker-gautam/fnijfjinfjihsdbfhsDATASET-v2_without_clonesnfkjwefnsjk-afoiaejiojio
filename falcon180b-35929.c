//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word_t {
    char word[MAX_WORD_LENGTH];
    int count;
};

void read_file(FILE *file, struct word_t *words) {
    char line[MAX_WORD_LENGTH];
    char *word = NULL;
    int i = 0;

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        word = strtok(line, ",.?!;:");

        while (word!= NULL) {
            if (i >= MAX_WORDS) {
                printf("Error: Too many words in file.\n");
                exit(1);
            }

            strcpy(words[i].word, word);
            words[i].count = 1;

            i++;

            word = strtok(NULL, ",.?!;:");
        }
    }
}

void count_words(struct word_t *words) {
    int i = 0;

    while (i < MAX_WORDS) {
        if (words[i].word[0]!= '\0') {
            words[i].count++;
        }

        i++;
    }
}

void print_word_counts(struct word_t *words) {
    int i = 0;

    while (i < MAX_WORDS) {
        if (words[i].word[0]!= '\0') {
            printf("%s: %d\n", words[i].word, words[i].count);
        }

        i++;
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Error: Please provide a file name as an argument.\n");
        return 1;
    }

    FILE *file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    struct word_t words[MAX_WORDS];

    read_file(file, words);

    count_words(words);

    print_word_counts(words);

    fclose(file);

    return 0;
}