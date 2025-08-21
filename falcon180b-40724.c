//Falcon-180B DATASET v1.0 Category: Text processing ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compare_words(const void *a, const void *b) {
    struct word_count *word1 = (struct word_count *) a;
    struct word_count *word2 = (struct word_count *) b;

    return strcmp(word1->word, word2->word);
}

int main() {
    FILE *input_file;
    char input_line[MAX_WORD_LENGTH];
    char *token;
    struct word_count word_counts[MAX_WORDS];
    int num_words = 0;

    input_file = fopen("input.txt", "r");

    if (input_file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(input_line, MAX_WORD_LENGTH, input_file)!= NULL) {
        token = strtok(input_line, " \t\n\r\f\v");

        while (token!= NULL) {
            int i;

            for (i = 0; i < num_words; i++) {
                if (strcmp(token, word_counts[i].word) == 0) {
                    word_counts[i].count++;
                    break;
                }
            }

            if (i == num_words) {
                if (num_words == MAX_WORDS) {
                    printf("Too many unique words in input file.\n");
                    exit(1);
                }

                strcpy(word_counts[num_words].word, token);
                word_counts[num_words].count = 1;
                num_words++;
            }

            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(input_file);

    qsort(word_counts, num_words, sizeof(struct word_count), compare_words);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}