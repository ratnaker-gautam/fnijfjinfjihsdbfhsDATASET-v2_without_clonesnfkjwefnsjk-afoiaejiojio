//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

struct word_frequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int compare_word_frequency(const void *a, const void *b) {
    struct word_frequency *word1 = (struct word_frequency *) a;
    struct word_frequency *word2 = (struct word_frequency *) b;

    return strcmp(word1->word, word2->word);
}

int main() {
    FILE *input_file;
    char line[100];
    char word[MAX_WORD_LENGTH];
    int word_length;
    int word_count = 0;
    struct word_frequency *word_frequency_table;

    input_file = fopen("input.txt", "r");

    if (input_file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    word_frequency_table = (struct word_frequency *) malloc(MAX_WORDS * sizeof(struct word_frequency));

    while (fgets(line, 100, input_file)!= NULL) {
        char *token = strtok(line, ",.?!;:");

        while (token!= NULL) {
            word_length = strlen(token);

            if (word_length <= MAX_WORD_LENGTH) {
                strcpy(word, token);
                word[word_length] = '\0';

                if (word_count >= MAX_WORDS) {
                    printf("Maximum number of words reached.\n");
                    break;
                }

                if (word_count == 0) {
                    strcpy(word_frequency_table[word_count].word, word);
                } else {
                    int i;
                    for (i = 0; i < word_count; i++) {
                        if (strcmp(word_frequency_table[i].word, word) == 0) {
                            word_frequency_table[i].frequency++;
                            break;
                        }
                    }

                    if (i == word_count) {
                        strcpy(word_frequency_table[word_count].word, word);
                    }
                }

                word_count++;
            }

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(input_file);

    qsort(word_frequency_table, word_count, sizeof(struct word_frequency), compare_word_frequency);

    printf("Word\tFrequency\n");

    for (int i = 0; i < word_count; i++) {
        printf("%s\t%d\n", word_frequency_table[i].word, word_frequency_table[i].frequency);
    }

    free(word_frequency_table);

    return 0;
}