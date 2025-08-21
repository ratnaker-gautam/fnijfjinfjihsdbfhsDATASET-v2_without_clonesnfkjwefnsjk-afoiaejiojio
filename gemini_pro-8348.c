//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *title;
    char *author;
    int num_pages;
    char *text;
} Book;

Book *read_book(char *filename) {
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
    char line[1024];
    if (fgets(line, sizeof(line), fp) == NULL) {
        free(book);
        fclose(fp);
        return NULL;
    }
    book->title = strdup(line);

    // Read the author
    if (fgets(line, sizeof(line), fp) == NULL) {
        free(book->title);
        free(book);
        fclose(fp);
        return NULL;
    }
    book->author = strdup(line);

    // Read the number of pages
    if (fgets(line, sizeof(line), fp) == NULL) {
        free(book->title);
        free(book->author);
        free(book);
        fclose(fp);
        return NULL;
    }
    book->num_pages = atoi(line);

    // Read the text
    book->text = malloc(book->num_pages * sizeof(char));
    if (book->text == NULL) {
        free(book->title);
        free(book->author);
        free(book);
        fclose(fp);
        return NULL;
    }
    fread(book->text, sizeof(char), book->num_pages, fp);

    fclose(fp);

    return book;
}

void print_book(Book *book) {
    printf("Title: %s\n", book->title);
    printf("Author: %s\n", book->author);
    printf("Number of pages: %d\n", book->num_pages);
    printf("Text:\n%s\n", book->text);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    Book *book = read_book(argv[1]);
    if (book == NULL) {
        fprintf(stderr, "Error reading book\n");
        return 1;
    }

    print_book(book);

    free(book->title);
    free(book->author);
    free(book->text);
    free(book);

    return 0;
}