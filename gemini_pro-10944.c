//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOK_SIZE 100000
#define MIN_PAGE_SIZE 10
#define MAX_PAGE_SIZE 1000

typedef struct {
    char *title;
    char *author;
    char *text;
    int num_pages;
    int page_size;
} Book;

Book *read_book(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return NULL;
    }

    Book *book = malloc(sizeof(Book));
    if (book == NULL) {
        fclose(fp);
        return NULL;
    }

    // Read the title
    char buffer[256];
    if (fgets(buffer, sizeof(buffer), fp) == NULL) {
        free(book);
        fclose(fp);
        return NULL;
    }
    book->title = malloc(strlen(buffer) + 1);
    if (book->title == NULL) {
        free(book);
        fclose(fp);
        return NULL;
    }
    strcpy(book->title, buffer);

    // Read the author
    if (fgets(buffer, sizeof(buffer), fp) == NULL) {
        free(book->title);
        free(book);
        fclose(fp);
        return NULL;
    }
    book->author = malloc(strlen(buffer) + 1);
    if (book->author == NULL) {
        free(book->title);
        free(book);
        fclose(fp);
        return NULL;
    }
    strcpy(book->author, buffer);

    // Read the text
    char *text = malloc(MAX_BOOK_SIZE);
    if (text == NULL) {
        free(book->title);
        free(book->author);
        free(book);
        fclose(fp);
        return NULL;
    }
    int num_lines = 0;
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        num_lines++;
        int len = strlen(buffer);
        if (len > 0) {
            buffer[len - 1] = '\0';  // Remove the newline
        }
        strcat(text, buffer);
        strcat(text, "\n");
    }
    book->text = text;
    book->num_pages = num_lines;

    // Calculate the page size
    book->page_size = (book->num_pages / MAX_PAGE_SIZE) + 1;
    if (book->page_size < MIN_PAGE_SIZE) {
        book->page_size = MIN_PAGE_SIZE;
    }

    fclose(fp);

    return book;
}

void print_book(Book *book) {
    printf("Title: %s\n", book->title);
    printf("Author: %s\n", book->author);
    printf("Text: %s\n", book->text);
}

void free_book(Book *book) {
    free(book->title);
    free(book->author);
    free(book->text);
    free(book);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    Book *book = read_book(argv[1]);
    if (book == NULL) {
        printf("Error: could not read book '%s'\n", argv[1]);
        return 1;
    }

    print_book(book);

    free_book(book);

    return 0;
}