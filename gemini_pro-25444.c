//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <assert.h>
#include <stdatomic.h>

typedef struct {
    char *buffer;
    size_t size;
    size_t capacity;
    atomic_size_t words;
} WordCounter;

static void wc_init(WordCounter *wc, size_t initial_capacity) {
    wc->buffer = malloc(initial_capacity);
    assert(wc->buffer != NULL);
    wc->size = 0;
    wc->capacity = initial_capacity;
    atomic_init(&wc->words, 0);
}

static void wc_deinit(WordCounter *wc) {
    free(wc->buffer);
}

static void wc_grow(WordCounter *wc) {
    size_t new_capacity = wc->capacity * 2;
    char *new_buffer = realloc(wc->buffer, new_capacity);
    assert(new_buffer != NULL);
    wc->buffer = new_buffer;
    wc->capacity = new_capacity;
}

static void wc_push_back(WordCounter *wc, char c) {
    if (wc->size == wc->capacity) {
        wc_grow(wc);
    }
    wc->buffer[wc->size++] = c;
}

static void wc_clear(WordCounter *wc) {
    wc->size = 0;
    atomic_store(&wc->words, 0);
}

static bool wc_is_word_char(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_';
}

static void wc_add_word(WordCounter *wc) {
    atomic_fetch_add(&wc->words, 1);
}

static size_t wc_get_words(WordCounter *wc) {
    return atomic_load(&wc->words);
}

static void wc_print_words(WordCounter *wc) {
    for (size_t i = 0; i < wc->size; i++) {
        if (wc_is_word_char(wc->buffer[i])) {
            putchar(wc->buffer[i]);
        } else {
            putchar(' ');
        }
    }
    putchar('\n');
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("fopen");
        return 1;
    }

    WordCounter wc;
    wc_init(&wc, 1024);

    char c;
    bool in_word = false;
    while ((c = fgetc(file)) != EOF) {
        if (wc_is_word_char(c)) {
            if (!in_word) {
                in_word = true;
                wc_clear(&wc);
            }
            wc_push_back(&wc, c);
        } else {
            in_word = false;
            if (wc_get_words(&wc) > 0) {
                wc_add_word(&wc);
                wc_print_words(&wc);
            }
        }
    }

    wc_deinit(&wc);
    fclose(file);

    return 0;
}