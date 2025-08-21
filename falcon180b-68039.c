//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_LINE_LENGTH 1000

typedef struct {
    char *word;
    int count;
} WordCount;

void init_word_count(WordCount *wc) {
    wc->word = NULL;
    wc->count = 0;
}

void add_word_count(WordCount *wc, char *word) {
    if (wc->word == NULL) {
        wc->word = strdup(word);
    } else {
        char *new_word = malloc(strlen(wc->word) + strlen(word) + 1);
        strcat(strcat(new_word, wc->word), word);
        free(wc->word);
        wc->word = new_word;
    }
    wc->count++;
}

int compare_word_count(const void *a, const void *b) {
    WordCount *wc1 = (WordCount *)a;
    WordCount *wc2 = (WordCount *)b;
    return wc2->count - wc1->count;
}

int main() {
    FILE *input_file = NULL;
    char input_line[MAX_LINE_LENGTH];
    char *word = NULL;
    WordCount word_counts[MAX_WORD_LENGTH];
    int num_word_counts = 0;

    init_word_count(word_counts);

    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file\n");
        exit(1);
    }

    while (fgets(input_line, MAX_LINE_LENGTH, input_file)!= NULL) {
        char *token = strtok(input_line, ",.?!;:");
        while (token!= NULL) {
            word = strtok(token, ",.?!;:");
            if (word!= NULL) {
                add_word_count(word_counts, word);
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(input_file);

    qsort(word_counts, num_word_counts, sizeof(WordCount), compare_word_count);

    for (int i = 0; i < num_word_counts; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}