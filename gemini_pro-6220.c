//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *title;
    char *author;
    char *content;
    int num_pages;
} Book;

Book *new_book(char *title, char *author, char *content, int num_pages) {
    Book *book = malloc(sizeof(Book));
    book->title = strdup(title);
    book->author = strdup(author);
    book->content = strdup(content);
    book->num_pages = num_pages;
    return book;
}

void free_book(Book *book) {
    free(book->title);
    free(book->author);
    free(book->content);
    free(book);
}

void print_book(Book *book) {
    printf("Title: %s\n", book->title);
    printf("Author: %s\n", book->author);
    printf("Content: %s\n", book->content);
    printf("Number of pages: %d\n", book->num_pages);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <book_file>\n", argv[0]);
        return 1;
    }

    FILE *f = fopen(argv[1], "r");
    if (f == NULL) {
        perror("Error opening file");
        return 1;
    }

    char *title = NULL;
    char *author = NULL;
    char *content = NULL;
    int num_pages = 0;

    // Read the book's title
    char line[1024];
    while (fgets(line, sizeof(line), f)) {
        if (strstr(line, "Title: ") != NULL) {
            title = strdup(line + 7);
            break;
        }
    }

    // Read the book's author
    while (fgets(line, sizeof(line), f)) {
        if (strstr(line, "Author: ") != NULL) {
            author = strdup(line + 8);
            break;
        }
    }

    // Read the book's content
    while (fgets(line, sizeof(line), f)) {
        if (strstr(line, "Content: ") != NULL) {
            content = strdup(line + 9);
            break;
        }
    }

    // Read the book's number of pages
    while (fgets(line, sizeof(line), f)) {
        if (strstr(line, "Number of pages: ") != NULL) {
            num_pages = atoi(line + 17);
            break;
        }
    }

    fclose(f);

    // Create the book
    Book *book = new_book(title, author, content, num_pages);

    // Print the book
    print_book(book);

    // Free the book
    free_book(book);

    return 0;
}