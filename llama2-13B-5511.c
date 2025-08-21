//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BOOK_NAME 20
#define MAX_AUTHOR 20
#define MAX_PAGES 100

typedef struct {
    char book_name[MAX_BOOK_NAME];
    char author[MAX_AUTHOR];
    int pages;
} book_info;

book_info current_book;

void init_book() {
    strcpy(current_book.book_name, "The Adventures of Happiness");
    strcpy(current_book.author, "Uncle Happy");
    current_book.pages = 100;
}

void display_book_info() {
    printf("Current Book: %s by %s (%d pages)\n",
           current_book.book_name, current_book.author, current_book.pages);
}

void turn_page() {
    if (current_book.pages > 0) {
        current_book.pages--;
        display_book_info();
    } else {
        printf("You reached the end of the book! 😢 Would you like to read another one? (y/n)\n");
        char choice;
        scanf("%c", &choice);
        if (choice == 'y') {
            init_book();
        } else {
            printf("Okay, bye! 👋\n");
            exit(0);
        }
    }
}

int main() {
    init_book();
    display_book_info();

    while (1) {
        turn_page();
    }

    return 0;
}