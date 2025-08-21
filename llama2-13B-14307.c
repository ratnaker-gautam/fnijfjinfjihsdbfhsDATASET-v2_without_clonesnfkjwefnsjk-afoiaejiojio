//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MIN_WORDS_PER_PAGE 50
#define MAX_WORDS_PER_PAGE 100
#define MIN_CHARS_PER_WORD 3
#define MAX_CHARS_PER_WORD 10

typedef struct {
    char *word;
    int frequency;
} word_t;

typedef struct {
    word_t words[100];
    int num_words;
} page_t;

void init_page(page_t *page) {
    page->num_words = 0;
    memset(page->words, 0, sizeof(page->words));
}

void add_word(page_t *page, char *word) {
    int i = 0;
    for (; i < page->num_words; i++) {
        if (strcmp(word, page->words[i].word) > 0) {
            break;
        }
    }
    if (i == page->num_words) {
        page->words[i].word = word;
        page->words[i].frequency = 1;
        page->num_words++;
    } else {
        page->words[i].frequency++;
    }
}

void print_page(page_t *page) {
    int i = 0;
    for (; i < page->num_words; i++) {
        printf("%d. %s (%d)\n", i + 1, page->words[i].word, page->words[i].frequency);
    }
}

int main() {
    srand(time(NULL));
    page_t page;
    init_page(&page);

    char word[10];
    int num_words = 0;
    int num_chars = 0;

    while (num_words < MIN_WORDS_PER_PAGE && num_chars < MIN_CHARS_PER_WORD) {
        int word_len = rand() % (MAX_CHARS_PER_WORD - MIN_CHARS_PER_WORD + 1) + MIN_CHARS_PER_WORD;
        char *word = malloc(word_len * sizeof(char));
        for (int i = 0; i < word_len; i++) {
            word[i] = 'a' + rand() % 26;
        }
        add_word(&page, word);
        num_words++;
        num_chars += word_len;
    }

    print_page(&page);

    return 0;
}