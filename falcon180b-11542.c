//Falcon-180B DATASET v1.0 Category: Database querying ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compare_words(const void *a, const void *b) {
    const struct word_count *word1 = a;
    const struct word_count *word2 = b;

    return strcmp(word1->word, word2->word);
}

int main() {
    FILE *input_file;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    struct word_count word_counts[MAX_WORDS];
    int num_words = 0;

    input_file = fopen("input.txt", "r");

    if (input_file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, input_file)!= NULL) {
        int i = 0;
        char *token = strtok(line, ",.!?;:");

        while (token!= NULL && i < MAX_WORDS) {
            strcpy(word_counts[i].word, token);
            word_counts[i].count = 1;
            i++;
            token = strtok(NULL, ",.!?;:");
        }
    }

    qsort(word_counts, num_words, sizeof(struct word_count), compare_words);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    fclose(input_file);
    return 0;
}