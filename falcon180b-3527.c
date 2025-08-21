//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word {
    char word[MAX_WORD_LENGTH];
    int count;
};

void add_word(struct word *word_list, int *num_words, char *word) {
    int i;
    for (i = 0; i < *num_words; i++) {
        if (strcmp(word_list[i].word, word) == 0) {
            word_list[i].count++;
            return;
        }
    }
    if (*num_words >= MAX_WORDS) {
        printf("Error: Too many words.\n");
        exit(1);
    }
    strcpy(word_list[*num_words].word, word);
    word_list[*num_words].count = 1;
    (*num_words)++;
}

void print_word_list(struct word *word_list, int num_words) {
    int i;
    for (i = 0; i < num_words; i++) {
        if (word_list[i].count > 1) {
            printf("%s (%d)\n", word_list[i].word, word_list[i].count);
        }
    }
}

int main() {
    FILE *file;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    int num_words = 0;
    struct word word_list[MAX_WORDS];
    int word_count = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            int i;
            for (i = 0; i < strlen(token); i++) {
                if (!isalpha(token[i])) {
                    token[i] = '\0';
                }
            }
            add_word(word_list, &num_words, token);
            token = strtok(NULL, ",.?!;:");
        }
        word_count++;
    }

    fclose(file);

    printf("Total number of words: %d\n", word_count);
    printf("Number of unique words: %d\n", num_words);
    print_word_list(word_list, num_words);

    return 0;
}