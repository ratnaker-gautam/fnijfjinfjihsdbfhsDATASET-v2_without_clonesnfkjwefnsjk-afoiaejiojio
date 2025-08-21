//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOK_SIZE 1000000
#define MAX_LINE_SIZE 500

typedef struct {
    char title[MAX_LINE_SIZE];
    char author[MAX_LINE_SIZE];
    char content[MAX_BOOK_SIZE];
    int num_pages;
} Book;

void load_book(FILE *file, Book *book) {
    fseek(file, 0, SEEK_SET);
    fgets(book->title, MAX_LINE_SIZE, file);
    fgets(book->author, MAX_LINE_SIZE, file);
    book->num_pages = 0;

    char line[MAX_LINE_SIZE];
    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        strcat(book->content, line);
        book->num_pages++;
    }
}

void display_book(Book *book) {
    printf("Title: %s\n", book->title);
    printf("Author: %s\n", book->author);
    printf("Number of pages: %d\n", book->num_pages);
}

int main() {
    FILE *file;
    file = fopen("example_book.txt", "r");

    if (file == NULL) {
        printf("File not found.\n");
        exit(1);
    }

    Book book;
    load_book(file, &book);

    display_book(&book);

    fclose(file);
    return 0;
}