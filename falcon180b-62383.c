//Falcon-180B DATASET v1.0 Category: Data mining ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compare_word_counts(const void *a, const void *b) {
    const struct word_count *wc1 = a;
    const struct word_count *wc2 = b;
    return wc2->count - wc1->count;
}

void process_word(char *word) {
    int i;
    for (i = 0; i < strlen(word); i++) {
        if (isalpha(word[i])) {
            word[i] = tolower(word[i]);
        }
    }
}

int main(int argc, char **argv) {
    FILE *input_file;
    char buffer[1024];
    char word[MAX_WORD_LENGTH];
    struct word_count word_counts[MAX_WORDS];
    int num_words = 0;
    int i;

    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(buffer, sizeof(buffer), input_file)!= NULL) {
        int j;
        char *token = strtok(buffer, " \t\n\r\f\v");
        while (token!= NULL) {
            strcpy(word, token);
            process_word(word);
            for (j = 0; j < num_words; j++) {
                if (strcmp(word, word_counts[j].word) == 0) {
                    word_counts[j].count++;
                    break;
                }
            }
            if (j == num_words) {
                if (num_words >= MAX_WORDS) {
                    printf("Maximum number of words reached.\n");
                    exit(1);
                }
                strcpy(word_counts[num_words].word, word);
                word_counts[num_words].count = 1;
                num_words++;
            }
            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(input_file);

    qsort(word_counts, num_words, sizeof(struct word_count), compare_word_counts);

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}