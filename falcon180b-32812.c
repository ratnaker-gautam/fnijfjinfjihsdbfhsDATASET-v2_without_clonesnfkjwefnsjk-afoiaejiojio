//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 100

struct word_count {
    char word[MAX_WORD_LEN];
    int count;
};

void read_file(const char *filename, struct word_count *word_counts, int *num_words) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file '%s'\n", filename);
        exit(1);
    }

    char line[4096];
    while (fgets(line, sizeof(line), file)!= NULL) {
        int len = strlen(line);
        char *word = line;
        while (len > 0) {
            char c = tolower(*word);
            if (isalpha(c)) {
                int i;
                for (i = 0; i < *num_words; i++) {
                    if (strcmp(word_counts[i].word, word) == 0) {
                        word_counts[i].count++;
                        break;
                    }
                }
                if (i == *num_words) {
                    if (*num_words >= MAX_WORDS) {
                        printf("Error: too many unique words in file\n");
                        exit(1);
                    }
                    strcpy(word_counts[*num_words].word, word);
                    word_counts[*num_words].count = 1;
                    (*num_words)++;
                }
            }
            word++;
            len--;
        }
    }

    fclose(file);
}

void print_word_counts(int num_words, struct word_count *word_counts) {
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    struct word_count word_counts[MAX_WORDS];
    int num_words = 0;

    read_file(argv[1], word_counts, &num_words);

    printf("Word frequencies:\n");
    print_word_counts(num_words, word_counts);

    return 0;
}