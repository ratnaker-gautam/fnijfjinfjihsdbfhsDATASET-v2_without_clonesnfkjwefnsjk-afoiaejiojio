//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LEN 30

struct word_t {
    char word[MAX_WORD_LEN];
    int count;
};

int compare_words(const void *a, const void *b) {
    const struct word_t *word_a = (const struct word_t *)a;
    const struct word_t *word_b = (const struct word_t *)b;
    return strcmp(word_a->word, word_b->word);
}

void load_words(FILE *file, struct word_t *words, int *word_count) {
    char line[MAX_WORD_LEN];
    while (fgets(line, MAX_WORD_LEN, file)!= NULL) {
        int i = 0;
        while (line[i]!= '\n' && i < MAX_WORD_LEN - 1) {
            if (isalpha(line[i])) {
                line[i] = tolower(line[i]);
            } else {
                line[i] = '\0';
                break;
            }
            i++;
        }
        if (strlen(line) > 0) {
            int j;
            for (j = 0; j < *word_count; j++) {
                if (strcmp(words[j].word, line) == 0) {
                    words[j].count++;
                    break;
                }
            }
            if (j == *word_count) {
                strcpy(words[*word_count].word, line);
                words[*word_count].count = 1;
                (*word_count)++;
            }
        }
    }
}

void save_words(FILE *file, struct word_t *words, int word_count) {
    qsort(words, word_count, sizeof(struct word_t), compare_words);
    for (int i = 0; i < word_count; i++) {
        fprintf(file, "%s %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <dictionary_file>\n", argv[0]);
        return 1;
    }
    FILE *dict_file = fopen(argv[1], "r");
    if (dict_file == NULL) {
        printf("Error opening dictionary file.\n");
        return 1;
    }
    int word_count = 0;
    struct word_t words[MAX_WORDS];
    load_words(dict_file, words, &word_count);
    fclose(dict_file);

    char input_word[MAX_WORD_LEN];
    printf("Enter a word to check: ");
    fgets(input_word, MAX_WORD_LEN, stdin);
    input_word[strcspn(input_word, "\n")] = '\0';

    int is_correct = 0;
    for (int i = 0; i < word_count; i++) {
        if (strcmp(words[i].word, input_word) == 0) {
            is_correct = 1;
            break;
        }
    }

    if (is_correct) {
        printf("'%s' is spelled correctly.\n", input_word);
    } else {
        printf("'%s' is not spelled correctly.\n", input_word);
    }

    return 0;
}