//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BOOK_NAME_LENGTH 50
#define MAX_AUTHOR_NAME_LENGTH 30
#define MAX_PAGES 500

typedef struct {
    char book_name[MAX_BOOK_NAME_LENGTH];
    char author_name[MAX_AUTHOR_NAME_LENGTH];
    int pages;
} book_info_t;

book_info_t current_book = {
    "The Great Gatsby",
    "F. Scott Fitzgerald",
    250
};

void open_book(const char* book_name) {
    if (strlen(book_name) > MAX_BOOK_NAME_LENGTH) {
        printf("Error: Book name too long\n");
        return;
    }

    current_book.book_name[0] = book_name[0];
    current_book.pages = 0;
}

void turn_page() {
    if (current_book.pages >= current_book.pages) {
        printf("Error: No more pages to turn\n");
        return;
    }

    current_book.pages++;
    printf("Page %d of %d\n", current_book.pages, current_book.pages);
}

void close_book() {
    printf("Closing book...\n");
}

int main() {
    srand(time(NULL));

    open_book("The Catcher in the Rye");
    turn_page();
    turn_page();
    turn_page();

    close_book();

    open_book("To Kill a Mockingbird");
    turn_page();
    turn_page();
    turn_page();

    close_book();

    return 0;
}