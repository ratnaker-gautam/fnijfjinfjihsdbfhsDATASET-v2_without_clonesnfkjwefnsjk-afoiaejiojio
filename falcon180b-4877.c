//Falcon-180B DATASET v1.0 Category: Image Classification system ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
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

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <text_file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    char line[1024];
    int line_count = 0;
    int total_words = 0;

    struct word_count words[MAX_WORDS];
    int num_words = 0;

    while (fgets(line, sizeof(line), fp)!= NULL) {
        line_count++;

        // Tokenize the line into words
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            total_words++;

            int i;
            for (i = 0; i < num_words; i++) {
                if (strcmp(token, words[i].word) == 0) {
                    words[i].count++;
                    break;
                }
            }

            if (i == num_words) {
                if (num_words == MAX_WORDS) {
                    printf("Maximum number of unique words reached (%d)\n", MAX_WORDS);
                    break;
                }

                strcpy(words[num_words].word, token);
                words[num_words].count = 1;
                num_words++;
            }

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(fp);

    qsort(words, num_words, sizeof(struct word_count), compare_words);

    printf("Total words: %d\n", total_words);
    printf("Unique words: %d\n", num_words);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}