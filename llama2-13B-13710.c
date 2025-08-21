//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PAGES 100
#define MAX_WORDS_PER_PAGE 20

typedef struct {
    char *title;
    char *author;
    char *content[MAX_WORDS_PER_PAGE];
} Book;

Book current_book;
int current_page = 0;
int word_counter = 0;

void init_book(const char *title, const char *author) {
    current_book.title = strdup(title);
    current_book.author = strdup(author);
    current_book.content[0] = "Once upon a time";
    word_counter = 1;
}

void turn_page() {
    if (current_page < MAX_PAGES - 1) {
        current_page++;
        word_counter = 0;
    }
}

void read_word() {
    if (word_counter < MAX_WORDS_PER_PAGE) {
        char *word = current_book.content[word_counter];
        printf("%s ", word);
        word_counter++;
    } else {
        turn_page();
    }
}

int main() {
    srand(time(NULL));

    // Initialize book
    init_book("The Adventures of Alice", "Lewis Carroll");

    // Read book
    while (1) {
        read_word();
        if (rand() % 2 == 0) {
            turn_page();
        }
    }

    return 0;
}