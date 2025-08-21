//MISTRAL-7B DATASET v1.0 Category: Spell checking ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct word {
    char *word;
    int is_misspelled;
} word_t;

void load_dictionary(char *filename, word_t **words, int *num_words);
void check_spelling(word_t *words, int num_words, char *word_to_check);

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <dictionary> <word>\n", argv[0]);
        return 1;
    }

    word_t *words = NULL;
    int num_words = 0;
    load_dictionary(argv[1], &words, &num_words);

    if (num_words <= 0) {
        printf("Error loading dictionary.\n");
        free_words(words, num_words);
        return 1;
    }

    check_spelling(words, num_words, argv[2]);
    free_words(words, num_words);

    return 0;
}

void load_dictionary(char *filename, word_t **words, int *num_words) {
    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        perror("Error opening file.");
        *num_words = 0;
        return;
    }

    *num_words = 0;
    *words = malloc(sizeof(word_t) * 1000);

    char line[1024];
    while (fgets(line, sizeof(line), file) != NULL) {
        int len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') line[len - 1] = '\0';

        char *word = strdup(line);
        (*words)[*num_words].word = word;
        (*words)[*num_words].is_misspelled = 0;
        (*num_words)++;

        if ((*num_words) >= 1000) {
            printf("Warning: dictionary file is too large.\n");
            break;
        }
    }

    fclose(file);
}

void free_words(word_t *words, int num_words) {
    for (int i = 0; i < num_words; i++) {
        free(words[i].word);
    }
    free(words);
}

void check_spelling(word_t *words, int num_words, char *word_to_check) {
    int len = strlen(word_to_check);
    for (int i = 0; i < num_words; i++) {
        if (strcasecmp(words[i].word, word_to_check) == 0) {
            printf("%s is spelled correctly.\n", word_to_check);
            return;
        }
        int diff = 0;
        for (int j = 0; j < len; j++) {
            if (isalpha(word_to_check[j]) && tolower(word_to_check[j]) != tolower(words[i].word[j])) {
                diff++;
                if (diff > 2) {
                    printf("%s is possibly misspelled as %s.\n", word_to_check, words[i].word);
                    words[i].is_misspelled = 1;
                    break;
                }
            }
        }
    }
    printf("%s is not in the dictionary.\n", word_to_check);
}