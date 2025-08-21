//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 50

struct word_frequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int compare_words(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int main() {
    FILE *input_file;
    char line[1000];
    char *token;
    struct word_frequency *word_list = NULL;
    int num_words = 0;

    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), input_file)!= NULL) {
        token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            // Convert word to lowercase and remove any leading/trailing white spaces
            int i = 0;
            while (isspace(token[i])) {
                i++;
            }
            int j = strlen(token) - 1;
            while (isspace(token[j])) {
                j--;
            }
            strncpy(word_list[num_words].word, token + i, MAX_WORD_LENGTH - 1);
            word_list[num_words].word[MAX_WORD_LENGTH - 1] = '\0';
            word_list[num_words].frequency++;
            num_words++;

            if (num_words >= MAX_WORDS) {
                printf("Error: maximum number of words exceeded.\n");
                exit(1);
            }

            token = strtok(NULL, ",.?!;:");
        }
    }

    qsort(word_list, num_words, sizeof(struct word_frequency), compare_words);

    printf("Word Frequency:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_list[i].word, word_list[i].frequency);
    }

    fclose(input_file);
    return 0;
}