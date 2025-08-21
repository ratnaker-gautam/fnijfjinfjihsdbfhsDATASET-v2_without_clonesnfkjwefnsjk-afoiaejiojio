//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: visionary
#include <stdio.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 1000

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

bool compare_words(const void *a, const void *b) {
    const struct word_count *word_a = a;
    const struct word_count *word_b = b;

    return strcmp(word_a->word, word_b->word) < 0;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    char line[MAX_WORD_LENGTH];
    struct word_count words[MAX_NUM_WORDS];
    int num_words = 0;

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            if (num_words >= MAX_NUM_WORDS) {
                printf("Error: Too many words in file\n");
                fclose(file);
                return 1;
            }

            int word_length = strlen(word);
            if (word_length > MAX_WORD_LENGTH) {
                printf("Error: Word '%s' is too long\n", word);
                fclose(file);
                return 1;
            }

            strcpy(words[num_words].word, word);
            words[num_words].count = 1;
            num_words++;

            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    qsort(words, num_words, sizeof(struct word_count), compare_words);

    printf("Word count:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}