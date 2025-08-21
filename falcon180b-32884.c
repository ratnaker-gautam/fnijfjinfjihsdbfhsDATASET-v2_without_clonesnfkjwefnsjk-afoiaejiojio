//Falcon-180B DATASET v1.0 Category: Data mining ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

void process_word(char *str) {
    int i;
    for (i = 0; str[i]!= '\0'; i++) {
        if (isalpha(str[i])) {
            str[i] = tolower(str[i]);
        } else {
            str[i] = '\0';
        }
    }
}

int compare_words(const void *a, const void *b) {
    struct word_count *wc1 = (struct word_count *)a;
    struct word_count *wc2 = (struct word_count *)b;
    return strcmp(wc1->word, wc2->word);
}

void count_words(char *filename, struct word_count *word_counts, int num_words) {
    FILE *fp;
    char line[1000];
    char *token;
    int i;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            process_word(token);
            i = 0;
            while (i < num_words && strcmp(word_counts[i].word, token)!= 0) {
                i++;
            }
            if (i == num_words) {
                if (num_words == MAX_WORDS) {
                    printf("Error: too many unique words in file\n");
                    fclose(fp);
                    exit(1);
                } else {
                    strcpy(word_counts[num_words].word, token);
                    word_counts[num_words].count = 1;
                    num_words++;
                }
            } else {
                word_counts[i].count++;
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(fp);
}

void print_word_counts(struct word_count *word_counts, int num_words) {
    qsort(word_counts, num_words, sizeof(struct word_count), compare_words);

    printf("Word counts:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    struct word_count word_counts[MAX_WORDS];
    int num_words = 0;

    count_words(argv[1], word_counts, num_words);
    print_word_counts(word_counts, num_words);

    return 0;
}