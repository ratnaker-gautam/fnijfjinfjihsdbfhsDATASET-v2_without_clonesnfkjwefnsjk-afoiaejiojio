//Falcon-180B DATASET v1.0 Category: Text processing ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 100

struct word_count {
    char word[MAX_WORD_LEN];
    int count;
};

int compare_words(const void *a, const void *b) {
    const struct word_count *wc1 = a;
    const struct word_count *wc2 = b;

    return strcmp(wc1->word, wc2->word);
}

void print_word_counts(int num_words, struct word_count *word_counts) {
    qsort(word_counts, num_words, sizeof(struct word_count), compare_words);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        return 1;
    }

    char line[MAX_WORD_LEN];
    char word[MAX_WORD_LEN];
    int num_words = 0;
    struct word_count word_counts[MAX_WORDS];

    while (fgets(line, MAX_WORD_LEN, file)!= NULL) {
        int len = strlen(line);
        int start = 0;

        while (start < len) {
            int end = start;

            while (end < len && isalnum(line[end])) {
                end++;
            }

            if (end - start > 0) {
                strncpy(word, line + start, end - start);
                word[end - start] = '\0';

                for (int i = 0; i < num_words; i++) {
                    if (strcmp(word_counts[i].word, word) == 0) {
                        word_counts[i].count++;
                        break;
                    }
                }

                if (num_words >= MAX_WORDS) {
                    printf("Error: maximum number of words exceeded\n");
                    fclose(file);
                    return 1;
                }

                strcpy(word_counts[num_words].word, word);
                word_counts[num_words].count = 1;
                num_words++;
            }

            start = end;
        }
    }

    fclose(file);
    print_word_counts(num_words, word_counts);

    return 0;
}