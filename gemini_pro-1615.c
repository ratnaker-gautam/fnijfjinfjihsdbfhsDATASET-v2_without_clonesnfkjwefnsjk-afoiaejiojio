//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} word_t;

static word_t words[MAX_WORDS];
static int num_words = 0;

static bool is_vowel(char c) {
    return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u' ||
           c == 'A' || c == 'E' || c == 'I' || c == 'O' || c == 'U';
}

static int compare_words(const void *a, const void *b) {
    return strcmp(((word_t *)a)->word, ((word_t *)b)->word);
}

static int load_dictionary(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return -1;
    }

    char line[MAX_WORD_LEN + 1];
    while (fgets(line, sizeof(line), fp) != NULL) {
        int len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') {
            line[len - 1] = '\0';
        }

        if (num_words >= MAX_WORDS) {
            fclose(fp);
            return -1;
        }

        strcpy(words[num_words].word, line);
        words[num_words].count = 0;
        num_words++;
    }

    fclose(fp);
    return 0;
}

static bool is_word_in_dictionary(const char *word) {
    word_t key;
    strcpy(key.word, word);

    word_t *found = bsearch(&key, words, num_words, sizeof(word_t), compare_words);
    return found != NULL;
}

static void increment_word_count(const char *word) {
    word_t key;
    strcpy(key.word, word);

    word_t *found = bsearch(&key, words, num_words, sizeof(word_t), compare_words);
    if (found != NULL) {
        found->count++;
    }
}

static void print_misspelled_words(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return;
    }

    char word[MAX_WORD_LEN + 1];
    while (fscanf(fp, "%s", word) != EOF) {
        int len = strlen(word);
        if (len > 0 && word[len - 1] == '.' || word[len - 1] == ',' || word[len - 1] == '?' || word[len - 1] == '!') {
            word[len - 1] = '\0';
        }

        if (!is_word_in_dictionary(word)) {
            printf("%s\n", word);
        } else {
            increment_word_count(word);
        }
    }

    fclose(fp);
}

static void print_word_counts(void) {
    for (int i = 0; i < num_words; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <dictionary> <text>\n", argv[0]);
        return EXIT_FAILURE;
    }

    if (load_dictionary(argv[1]) != 0) {
        fprintf(stderr, "Error loading dictionary: %s\n", argv[1]);
        return EXIT_FAILURE;
    }

    print_misspelled_words(argv[2]);
    print_word_counts();

    return EXIT_SUCCESS;
}