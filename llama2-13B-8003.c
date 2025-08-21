//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BOOK_NAME_LENGTH 20
#define MAX_AUTHOR_NAME_LENGTH 20
#define MAX_PAGE_COUNT 100

typedef struct {
    char book_name[MAX_BOOK_NAME_LENGTH];
    char author_name[MAX_AUTHOR_NAME_LENGTH];
    int page_count;
} Book;

Book current_book;

void init_book(Book *book) {
    strcpy(book->book_name, "Untitled");
    strcpy(book->author_name, "Unknown");
    book->page_count = 0;
}

void set_book_info(Book *book, char *book_name, char *author_name) {
    strcpy(book->book_name, book_name);
    strcpy(book->author_name, author_name);
}

void increment_page(Book *book) {
    book->page_count++;
}

void print_book_info(Book *book) {
    printf("Book: %s\nAuthor: %s\nPage Count: %d\n",
           book->book_name, book->author_name, book->page_count);
}

int main() {
    Book book;
    init_book(&book);

    // Add book information
    char book_name[] = "The Great Gatsby";
    char author_name[] = "F. Scott Fitzgerald";
    set_book_info(&book, book_name, author_name);

    // Increment page count
    increment_page(&book);

    // Print book information
    print_book_info(&book);

    // Add more books and pages
    Book another_book;
    init_book(&another_book);

    char another_book_name[] = "To Kill a Mockingbird";
    char another_author_name[] = "Harper Lee";
    set_book_info(&another_book, another_book_name, another_author_name);

    increment_page(&another_book);

    print_book_info(&another_book);

    return 0;
}