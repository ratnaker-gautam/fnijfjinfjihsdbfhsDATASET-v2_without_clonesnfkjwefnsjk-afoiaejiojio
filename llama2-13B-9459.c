//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <sys/time.h>
#include <unistd.h>
#include <getopt.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <utime.h>

#define MAX_BOOK_NAME 1024
#define MAX_AUTHOR_NAME 1024
#define MAX_PAGE_COUNT 1024
#define MAX_WORD_COUNT 1024
#define MAX_LINE_COUNT 1024

typedef struct {
    char *book_name;
    char *author_name;
    int page_count;
    int word_count;
    int line_count;
} book_info_t;

book_info_t current_book;
book_info_t previous_book;

void init_book_info(book_info_t *book) {
    book->book_name = malloc(MAX_BOOK_NAME);
    book->author_name = malloc(MAX_AUTHOR_NAME);
    book->page_count = 0;
    book->word_count = 0;
    book->line_count = 0;
}

void update_book_info(book_info_t *book, int page, int word, int line) {
    book->page_count++;
    book->word_count += word;
    book->line_count += line;
}

void print_book_info(book_info_t *book) {
    printf("Book: %s\n", book->book_name);
    printf("Author: %s\n", book->author_name);
    printf("Page Count: %d\n", book->page_count);
    printf("Word Count: %d\n", book->word_count);
    printf("Line Count: %d\n", book->line_count);
}

int main(int argc, char *argv[]) {
    int opt;
    while ((opt = getopt(argc, argv, "h")) != -1) {
        switch (opt) {
            case 'h':
                printf("Usage: %s [options]\n", argv[0]);
                printf("Options:\n");
                printf("  -h, --help                Show this help message and exit\n");
                printf("  <book_name> <author_name>  Set the book name and author name\n");
                printf("  <page> <word> <line>      Set the page, word, and line counts\n");
                exit(EXIT_SUCCESS);
            default:
                break;
        }
    }

    init_book_info(&current_book);
    init_book_info(&previous_book);

    while (1) {
        printf("Current Book: %s\n", current_book.book_name);
        printf("Previous Book: %s\n", previous_book.book_name);

        // Update current book information
        int page, word, line;
        scanf("%d %d %d", &page, &word, &line);
        update_book_info(&current_book, page, word, line);

        // Print current book information
        print_book_info(&current_book);

        // Switch to previous book
        previous_book = current_book;
        current_book.book_name = malloc(MAX_BOOK_NAME);
        current_book.author_name = malloc(MAX_AUTHOR_NAME);
        current_book.page_count = 0;
        current_book.word_count = 0;
        current_book.line_count = 0;
    }

    return 0;
}