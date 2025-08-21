//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_FILE_SIZE (1024 * 1024) // 1 MB

struct word {
    char word[MAX_WORD_LENGTH];
    int count;
};

bool is_word_char(char c) {
    return isalnum(c) || c == '_';
}

int compare_words(const void *a, const void *b) {
    const struct word *word1 = a;
    const struct word *word2 = b;
    return strcmp(word1->word, word2->word);
}

void process_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        exit(1);
    }

    char ch;
    struct word words[1000];
    int num_words = 0;

    while ((ch = fgetc(file))!= EOF) {
        if (is_word_char(ch)) {
            char word[MAX_WORD_LENGTH];
            int word_length = 0;

            while (is_word_char(ch)) {
                if (word_length >= MAX_WORD_LENGTH - 1) {
                    break;
                }
                word[word_length++] = tolower(ch);
                ch = fgetc(file);
            }
            word[word_length] = '\0';

            for (int i = 0; i < num_words; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    break;
                }
            }

            if (num_words >= 1000) {
                fprintf(stderr, "Error: too many words in file %s\n", filename);
                exit(1);
            }

            strcpy(words[num_words].word, word);
            words[num_words].count = 1;
            num_words++;
        }
    }

    fclose(file);

    qsort(words, num_words, sizeof(struct word), compare_words);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    process_file(argv[1]);

    return 0;
}