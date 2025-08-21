//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORDS 10000
#define WORD_LEN 20

struct word_count {
    char word[WORD_LEN];
    int count;
};

bool compare_words(const void *a, const void *b) {
    const struct word_count *word1 = a;
    const struct word_count *word2 = b;

    return strcmp(word1->word, word2->word) < 0;
}

int main() {
    FILE *file;
    char line[100];
    char word[WORD_LEN];
    char delim[] = " \t\n\r\f.,?!;:\"'()[]{}<>";
    struct word_count words[MAX_WORDS];
    int num_words = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, delim);
        while (token!= NULL) {
            strncpy(word, token, WORD_LEN);
            word[WORD_LEN - 1] = '\0';

            for (int i = 0; i < num_words; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    words[i].count++;
                    break;
                }
            }

            if (num_words >= MAX_WORDS) {
                printf("Error: maximum number of words exceeded.\n");
                exit(1);
            }

            strcpy(words[num_words].word, word);
            words[num_words].count = 1;
            num_words++;

            token = strtok(NULL, delim);
        }
    }

    fclose(file);

    qsort(words, num_words, sizeof(struct word_count), compare_words);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}