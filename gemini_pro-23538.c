//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>

#define MAX_LINE_LENGTH 1024
#define MAX_LINES_PER_PAGE 20

typedef struct {
    char *text;
    size_t length;
} Line;

typedef struct {
    Line *lines;
    size_t num_lines;
} Page;

typedef struct {
    FILE *file;
    Page *pages;
    size_t num_pages;
    size_t current_page;
} Book;

Book *book_new(const char *filename) {
    Book *book = malloc(sizeof(Book));
    if (!book) {
        return NULL;
    }

    book->file = fopen(filename, "r");
    if (!book->file) {
        free(book);
        return NULL;
    }

    book->pages = NULL;
    book->num_pages = 0;
    book->current_page = 0;

    return book;
}

void book_free(Book *book) {
    if (!book) {
        return;
    }

    if (book->file) {
        fclose(book->file);
    }

    if (book->pages) {
        for (size_t i = 0; i < book->num_pages; i++) {
            if (book->pages[i].lines) {
                for (size_t j = 0; j < book->pages[i].num_lines; j++) {
                    if (book->pages[i].lines[j].text) {
                        free(book->pages[i].lines[j].text);
                    }
                }
                free(book->pages[i].lines);
            }
        }
        free(book->pages);
    }

    free(book);
}

bool book_load_page(Book *book, size_t page_index) {
    if (!book || !book->file || page_index >= book->num_pages) {
        return false;
    }

    Page *page = &book->pages[page_index];

    char line_buffer[MAX_LINE_LENGTH];
    size_t num_lines = 0;
    size_t max_lines = MAX_LINES_PER_PAGE;
    page->lines = malloc(sizeof(Line) * max_lines);
    if (!page->lines) {
        return false;
    }

    while (fgets(line_buffer, MAX_LINE_LENGTH, book->file)) {
        size_t line_length = strlen(line_buffer);
        if (line_buffer[line_length - 1] == '\n') {
            line_length--;
        }

        page->lines[num_lines].text = malloc(line_length + 1);
        if (!page->lines[num_lines].text) {
            return false;
        }
        memcpy(page->lines[num_lines].text, line_buffer, line_length);
        page->lines[num_lines].text[line_length] = '\0';

        num_lines++;
        if (num_lines == max_lines) {
            max_lines *= 2;
            page->lines = realloc(page->lines, sizeof(Line) * max_lines);
            if (!page->lines) {
                return false;
            }
        }
    }

    page->num_lines = num_lines;

    return true;
}

void book_unload_page(Book *book, size_t page_index) {
    if (!book || !book->pages || page_index >= book->num_pages) {
        return;
    }

    Page *page = &book->pages[page_index];

    for (size_t i = 0; i < page->num_lines; i++) {
        if (page->lines[i].text) {
            free(page->lines[i].text);
        }
    }
    free(page->lines);
    page->lines = NULL;
    page->num_lines = 0;
}

bool book_load_all_pages(Book *book) {
    if (!book || !book->file) {
        return false;
    }

    fseek(book->file, 0, SEEK_END);
    size_t file_size = ftell(book->file);
    fseek(book->file, 0, SEEK_SET);

    size_t num_pages = file_size / (MAX_LINES_PER_PAGE * MAX_LINE_LENGTH);
    if (file_size % (MAX_LINES_PER_PAGE * MAX_LINE_LENGTH) > 0) {
        num_pages++;
    }

    book->pages = malloc(sizeof(Page) * num_pages);
    if (!book->pages) {
        return false;
    }
    book->num_pages = num_pages;

    for (size_t i = 0; i < book->num_pages; i++) {
        if (!book_load_page(book, i)) {
            return false;
        }
    }

    return true;
}

void book_unload_all_pages(Book *book) {
    if (!book || !book->pages) {
        return;
    }

    for (size_t i = 0; i < book->num_pages; i++) {
        book_unload_page(book, i);
    }
    free(book->pages);
    book->pages = NULL;
    book->num_pages = 0;
}

bool book_goto_page(Book *book, size_t page_index) {
    if (!book || page_index >= book->num_pages) {
        return false;
    }

    book_unload_page(book, book->current_page);
    book->current_page = page_index;
    return book_load_page(book, book->current_page);
}

void book_print_page(Book *book) {
    if (!book || !book->pages || book->current_page >= book->num_pages) {
        return;
    }

    Page *page = &book->pages[book->current_page];

    for (size_t i = 0; i < page->num_lines; i++) {
        printf("%s\n", page->lines[i].text);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Book *book = book_new(argv[1]);
    if (!book) {
        printf("Error: could not open book file '%s': %s\n", argv[1], strerror(errno));
        return EXIT_FAILURE;
    }

    if (!book_load_all_pages(book)) {
        printf("Error: could not load book pages from file '%s': %s\n", argv[1], strerror(errno));
        book_free(book);
        return EXIT_FAILURE;
    }

    book_goto_page(book, 0);
    book_print_page(book);

    book_free(book);

    return EXIT_SUCCESS;
}