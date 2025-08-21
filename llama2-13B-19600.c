//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BOOK_NAME 50
#define MAX_AUTHOR_NAME 25
#define MAX_PAGES 1000

typedef struct {
    char book_name[MAX_BOOK_NAME];
    char author_name[MAX_AUTHOR_NAME];
    int pages;
} book_t;

book_t current_book;

void init_book(void) {
    strcpy(current_book.book_name, "The Adventures of Curious Carl");
    strcpy(current_book.author_name, "Crafty Coder");
    current_book.pages = 100;
}

void turn_page(void) {
    if (current_book.pages > 0) {
        current_book.pages--;
    } else {
        printf("Oops, you've reached the end of the book!\n");
    }
}

void display_book_info(void) {
    printf("Book: %s\n", current_book.book_name);
    printf("Author: %s\n", current_book.author_name);
    printf("Pages: %d\n", current_book.pages);
}

int main(void) {
    srand(time(NULL));

    init_book();

    while (1) {
        display_book_info();

        int choice = getchar();

        switch (choice) {
            case 'p':
                turn_page();
                break;
            case 'q':
                printf("Thanks for reading, curious Carl!\n");
                exit(0);
                break;
            default:
                printf("Invalid input. Try again!\n");
                break;
        }
    }

    return 0;
}