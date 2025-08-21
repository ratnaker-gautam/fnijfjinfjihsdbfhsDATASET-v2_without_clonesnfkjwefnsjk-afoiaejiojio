//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 64

struct word_frequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int compare_words(const void *a, const void *b) {
    const struct word_frequency *word1 = a;
    const struct word_frequency *word2 = b;

    return strcasecmp(word1->word, word2->word);
}

int main() {
    FILE *input_file;
    char input_buffer[1024];
    char *word;
    struct word_frequency *word_frequency_table = NULL;
    int num_words = 0;
    int i;

    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(input_buffer, sizeof(input_buffer), input_file)!= NULL) {
        word = strtok(input_buffer, ",.?!;:");
        while (word!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Maximum number of words reached.\n");
                exit(1);
            }

            if (strlen(word) > MAX_WORD_LENGTH) {
                printf("Word too long: %s\n", word);
                exit(1);
            }

            for (i = 0; i < num_words; i++) {
                if (strcmp(word_frequency_table[i].word, word) == 0) {
                    word_frequency_table[i].frequency++;
                    break;
                }
            }

            if (i == num_words) {
                word_frequency_table = realloc(word_frequency_table, sizeof(struct word_frequency) * (num_words + 1));
                if (word_frequency_table == NULL) {
                    printf("Memory error.\n");
                    exit(1);
                }

                strcpy(word_frequency_table[num_words].word, word);
                word_frequency_table[num_words].frequency = 1;
                num_words++;
            }

            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(input_file);

    qsort(word_frequency_table, num_words, sizeof(struct word_frequency), compare_words);

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_frequency_table[i].word, word_frequency_table[i].frequency);
    }

    free(word_frequency_table);

    return 0;
}