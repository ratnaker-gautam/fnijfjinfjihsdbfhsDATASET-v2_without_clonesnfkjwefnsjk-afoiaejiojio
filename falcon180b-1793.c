//Falcon-180B DATASET v1.0 Category: File handling ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORDS 100

typedef struct {
    char *word;
    int count;
} WordCount;

int compare_words(const void *a, const void *b) {
    const WordCount *wc1 = a;
    const WordCount *wc2 = b;
    return strcmp(wc1->word, wc2->word);
}

int main(int argc, char *argv[]) {
    FILE *input_file;
    char line[MAX_LINE_LENGTH];
    char *token;
    WordCount word_counts[MAX_WORDS];
    int num_words = 0;
    int i;

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        fprintf(stderr, "Error opening file '%s'\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        num_words = 0;
        token = strtok(line, ",.?!;:\"'");
        while (token!= NULL) {
            if (num_words >= MAX_WORDS) {
                fprintf(stderr, "Too many unique words in line\n");
                break;
            }
            for (i = 0; i < num_words; i++) {
                if (strcmp(token, word_counts[i].word) == 0) {
                    word_counts[i].count++;
                    break;
                }
            }
            if (i == num_words) {
                word_counts[num_words].word = strdup(token);
                word_counts[num_words].count = 1;
                num_words++;
            }
            token = strtok(NULL, ",.?!;:\"'");
        }
    }

    qsort(word_counts, num_words, sizeof(WordCount), compare_words);

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    fclose(input_file);

    return 0;
}