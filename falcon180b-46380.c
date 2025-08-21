//Falcon-180B DATASET v1.0 Category: Text processing ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

struct word_t {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compare_words(const void *a, const void *b) {
    const struct word_t *word_a = a;
    const struct word_t *word_b = b;

    return strcmp(word_a->word, word_b->word);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    char line[1024];
    char word[MAX_WORD_LENGTH];
    int word_count = 0;
    int line_count = 0;

    struct word_t words[MAX_WORDS];
    int num_words = 0;

    while (fgets(line, sizeof(line), file)!= NULL) {
        line_count++;

        char *p = line;
        while ((p = strtok(p, " \t\r\n\f\v,.?!;:\"'"))!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Error: Too many words in file.\n");
                return 1;
            }

            strcpy(words[num_words].word, p);
            words[num_words].count = 0;

            num_words++;
        }

        for (int i = 0; i < num_words; i++) {
            words[i].count++;
        }
    }

    qsort(words, num_words, sizeof(struct word_t), compare_words);

    if (num_words == 0) {
        printf("The file is empty or contains no words.\n");
    } else {
        printf("Total number of lines: %d\n", line_count);
        printf("Total number of words: %d\n", word_count);
        printf("Top 10 most frequent words:\n");

        for (int i = 0; i < 10 && i < num_words; i++) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }

    return 0;
}