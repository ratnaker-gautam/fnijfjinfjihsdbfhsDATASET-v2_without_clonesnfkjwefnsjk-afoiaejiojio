//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 50

struct word_count {
    char word[MAX_WORD_LEN];
    int count;
};

int compare_words(const void *a, const void *b) {
    const struct word_count *wc1 = a;
    const struct word_count *wc2 = b;

    return strcasecmp(wc1->word, wc2->word);
}

int main() {
    FILE *file;
    char line[1000];
    char word[MAX_WORD_LEN];
    struct word_count words[MAX_WORDS];
    int num_words = 0;
    int i;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, ",.!?;:\"'`-");
        while (token!= NULL) {
            int len = strlen(token);
            if (len > MAX_WORD_LEN) {
                len = MAX_WORD_LEN;
            }
            strncpy(word, token, len);
            word[len] = '\0';

            for (i = 0; i < num_words; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    words[i].count++;
                    break;
                }
            }

            if (i == num_words) {
                strcpy(words[num_words].word, word);
                words[num_words].count = 1;
                num_words++;

                if (num_words >= MAX_WORDS) {
                    printf("Error: Too many words.\n");
                    return 1;
                }
            }

            token = strtok(NULL, ",.!?;:\"'`-");
        }
    }

    fclose(file);

    qsort(words, num_words, sizeof(struct word_count), compare_words);

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}