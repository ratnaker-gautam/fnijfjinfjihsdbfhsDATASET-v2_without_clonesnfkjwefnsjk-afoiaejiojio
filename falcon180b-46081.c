//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

struct word_frequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int compare_words(const void *a, const void *b) {
    struct word_frequency *word_a = (struct word_frequency *)a;
    struct word_frequency *word_b = (struct word_frequency *)b;

    return strcmp(word_a->word, word_b->word);
}

int main() {
    FILE *file;
    char line[1024];
    char word[MAX_WORD_LENGTH];
    int word_length;
    int i;

    struct word_frequency *word_frequency_table = malloc(MAX_WORDS * sizeof(struct word_frequency));
    if (word_frequency_table == NULL) {
        printf("Error: Could not allocate memory for word frequency table.\n");
        return 1;
    }

    for (i = 0; i < MAX_WORDS; i++) {
        word_frequency_table[i].word[0] = '\0';
        word_frequency_table[i].frequency = 0;
    }

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, ",.!?;:\"'");
        while (token!= NULL) {
            word_length = strlen(token);
            if (word_length > MAX_WORD_LENGTH) {
                word_length = MAX_WORD_LENGTH;
            }

            strncpy(word, token, word_length);
            word[word_length] = '\0';

            struct word_frequency *word_entry = bsearch(word, word_frequency_table, MAX_WORDS, sizeof(struct word_frequency), compare_words);

            if (word_entry == NULL) {
                word_entry = &word_frequency_table[MAX_WORDS - 1];
                strcpy(word_entry->word, word);
                word_frequency_table[MAX_WORDS - 1] = *word_entry;
            }

            word_entry->frequency++;

            token = strtok(NULL, ",.!?;:\"'");
        }
    }

    fclose(file);

    qsort(word_frequency_table, MAX_WORDS, sizeof(struct word_frequency), compare_words);

    printf("Word\tFrequency\n");
    for (i = 0; i < MAX_WORDS; i++) {
        if (word_frequency_table[i].word[0]!= '\0') {
            printf("%s\t%d\n", word_frequency_table[i].word, word_frequency_table[i].frequency);
        }
    }

    return 0;
}