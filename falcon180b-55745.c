//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define WORD_LENGTH 50

struct word {
    char text[WORD_LENGTH];
    int count;
};

int compare_words(const void *a, const void *b) {
    struct word *word_a = (struct word *)a;
    struct word *word_b = (struct word *)b;

    return strcmp(word_a->text, word_b->text);
}

void read_file(FILE *file, struct word *words, int *num_words) {
    char line[100];
    char *word;
    int i = 0;

    while (fgets(line, sizeof(line), file)!= NULL) {
        word = strtok(line, ",.!?;:");

        while (word!= NULL) {
            if (i >= *num_words) {
                *num_words += 10;
                words = realloc(words, sizeof(struct word) * *num_words);
            }

            strcpy(words[i].text, word);
            words[i].count = 1;

            i++;

            word = strtok(NULL, ",.!?;:");
        }
    }
}

void print_word_counts(struct word *words, int num_words) {
    qsort(words, num_words, sizeof(struct word), compare_words);

    for (int i = 0; i < num_words; i++) {
        if (words[i].count > 1) {
            printf("%s: %d\n", words[i].text, words[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    struct word *words = malloc(sizeof(struct word) * MAX_WORDS);
    int num_words = 0;

    read_file(file, words, &num_words);

    print_word_counts(words, num_words);

    fclose(file);
    free(words);

    return 0;
}