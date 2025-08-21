//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LEN 50

struct word_t {
    char word[WORD_LEN];
    int count;
};

int compare_words(const void *a, const void *b) {
    const struct word_t *word_a = (const struct word_t *)a;
    const struct word_t *word_b = (const struct word_t *)b;

    return strcmp(word_a->word, word_b->word);
}

int main() {
    FILE *input_file;
    char input_line[100];
    char *word;
    struct word_t words[MAX_WORDS];
    int num_words = 0;

    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(input_line, 100, input_file)!= NULL) {
        word = strtok(input_line, ",.?!;:");
        while (word!= NULL) {
            int i;
            for (i = 0; i < num_words; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == num_words) {
                if (num_words >= MAX_WORDS) {
                    printf("Error: maximum number of words reached.\n");
                    exit(1);
                }
                strcpy(words[num_words].word, word);
                words[num_words].count = 1;
                num_words++;
            }
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(input_file);

    qsort(words, num_words, sizeof(struct word_t), compare_words);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}