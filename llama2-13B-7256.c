//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BOOK_SIZE 1024
#define MAX_PAGES 50

typedef struct {
    char title[50];
    char author[50];
    char content[MAX_BOOK_SIZE];
} Book;

Book current_book;
int current_page = 0;
int page_count = 0;

void init_book(Book *book, char *title, char *author, char *content) {
    strcpy(book->title, title);
    strcpy(book->author, author);
    strcpy(book->content, content);
}

void turn_page() {
    current_page++;
    if (current_page >= page_count) {
        current_page = 0;
    }
}

void display_book() {
    printf("Book Title: %s\n", current_book.title);
    printf("Book Author: %s\n", current_book.author);
    printf("Page %d of %d\n", current_page + 1, page_count);
    printf("%s\n", current_book.content + (current_page * 50));
}

int main() {
    srand(time(0));

    Book books[] = {
        {"Alice in Wonderland", "Lewis Carroll", "Once upon a time..."},
        {"Pride and Prejudice", "Jane Austen", "It is a truth universally acknowledged..."},
        {"The Great Gatsby", "F. Scott Fitzgerald", "In the town of West Egg..."},
    };

    int book_choice = rand() % sizeof(books) / sizeof(books[0]);
    Book *current_book = &books[book_choice];

    init_book(current_book, current_book->title, current_book->author, current_book->content);

    while (1) {
        display_book();
        turn_page();
        if (current_page >= page_count) {
            break;
        }
    }

    return 0;
}