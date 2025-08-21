//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: genious
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LEN 30

typedef struct {
    char word[MAX_WORD_LEN + 1];
    int count;
} word_t;

word_t dictionary[MAX_WORDS];
int num_words = 0;

void load_dictionary(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening dictionary file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_WORD_LEN + 1];
    while (fgets(line, sizeof(line), fp)) {
        int len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') {
            line[len - 1] = '\0';
        }

        if (num_words < MAX_WORDS) {
            strcpy(dictionary[num_words].word, line);
            dictionary[num_words].count = 0;
            num_words++;
        }
    }

    fclose(fp);
}

int compare_words(const void *a, const void *b) {
    const word_t *wa = (const word_t *)a;
    const word_t *wb = (const word_t *)b;

    return strcmp(wa->word, wb->word);
}

void check_spelling(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening text file");
        exit(EXIT_FAILURE);
    }

    char word[MAX_WORD_LEN + 1];
    while (fscanf(fp, "%s", word) != EOF) {
        int len = strlen(word);
        if (len > 0 && word[len - 1] == ',') {
            word[len - 1] = '\0';
        }

        if (len > 0 && word[len - 1] == '.') {
            word[len - 1] = '\0';
        }

        for (int i = 0; i < len; i++) {
            word[i] = tolower(word[i]);
        }

        qsort(dictionary, num_words, sizeof(word_t), compare_words);

        word_t *found = bsearch(&word, dictionary, num_words, sizeof(word_t), compare_words);
        if (found == NULL) {
            printf("%s is not in the dictionary\n", word);
        } else {
            found->count++;
        }
    }

    fclose(fp);
}

void print_results() {
    for (int i = 0; i < num_words; i++) {
        if (dictionary[i].count > 0) {
            printf("%s: %d\n", dictionary[i].word, dictionary[i].count);
        }
    }
}

int main(int argc, char **argv) {
    if (argc < 3) {
        printf("Usage: %s <dictionary> <text>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    load_dictionary(argv[1]);
    check_spelling(argv[2]);
    print_results();

    return EXIT_SUCCESS;
}