//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

struct word_count {
    char word[MAX_WORD_LEN];
    int count;
};

int compare(const void *a, const void *b) {
    struct word_count *wc_a = (struct word_count *)a;
    struct word_count *wc_b = (struct word_count *)b;

    return strcmp(wc_a->word, wc_b->word);
}

int main() {
    FILE *input_file;
    char line[100];
    char *token;
    struct word_count *word_counts = NULL;
    int num_words = 0;

    input_file = fopen("input.txt", "r");

    if (input_file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(line, 100, input_file)!= NULL) {
        token = strtok(line, ",.?!;:");

        while (token!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Error: Maximum number of words reached.\n");
                exit(1);
            }

            strncpy(word_counts[num_words].word, token, MAX_WORD_LEN);
            word_counts[num_words].count++;
            num_words++;

            if (num_words == MAX_WORDS)
                break;

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(input_file);

    qsort(word_counts, num_words, sizeof(struct word_count), compare);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    free(word_counts);

    return 0;
}