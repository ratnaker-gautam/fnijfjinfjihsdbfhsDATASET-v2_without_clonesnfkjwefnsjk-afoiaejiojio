//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct _word {
    char *text;
    size_t len;
} word_t;

void _split_word(const char *input, size_t *pos, word_t *words, size_t *num_words) {
    size_t i = 0;
    size_t word_len = 0;

    *num_words = 0;

    while (*(input + *pos) != '\0') {
        if (*(input + *pos) == ' ') {
            if (i > 0) {
                words[*num_words].text = malloc(word_len + 1);
                strncpy(words[*num_words].text, input + i, word_len);
                words[*num_words].text[word_len] = '\0';
                words[*num_words].len = word_len;
                *num_words += 1;

                i = 0;
                word_len = 0;
            }
            *pos += 1;
        } else {
            if (i == 0) {
                *pos += 1;
                i = 1;
            }
            word_len += 1;
        }
    }

    if (i > 0) {
        words[*num_words].text = malloc(word_len + 1);
        strncpy(words[*num_words].text, input + i, word_len);
        words[*num_words].text[word_len] = '\0';
        words[*num_words].len = word_len;
        *num_words += 1;
    }
}

size_t _count_word(const char *input, const char *word) {
    size_t pos = 0;
    size_t num_words = 0;
    word_t *words = malloc(1024 * sizeof(word_t));

    _split_word(input, &pos, words, &num_words);

    size_t count = 0;
    for (size_t i = 0; i < num_words; i++) {
        if (num_words > 1024) {
            free(words);
            return 0;
        }

        if (strcmp(words[i].text, word) == 0) {
            count += words[i].len / strlen(word) + 1;
        }
    }

    free(words);
    return count;
}

int main() {
    char *input = "The quick brown fox jumps over the lazy dog. The quick brown fox jumps over the lazy dog.";
    const char *word = "the";

    size_t count = _count_word(input, word);

    printf("Count of '%s' in '%s': %zu\n", word, input, count);

    return 0;
}