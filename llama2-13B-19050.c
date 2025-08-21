//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BOOK_TITLE 256
#define MAX_AUTHOR 64
#define MAX_PAGES 1024

typedef struct {
    char title[MAX_BOOK_TITLE];
    char author[MAX_AUTHOR];
    int pages;
} book_t;

book_t books[] = {
    {"The Great Gatsby", "F. Scott Fitzgerald", 300},
    {"To Kill a Mockingbird", "Harper Lee", 320},
    {"1984", "George Orwell", 400},
    {"The Catcher in the Rye", "J.D. Salinger", 256},
    {"Pride and Prejudice", "Jane Austen", 384},
    {"The Hitchhiker's Guide to the Galaxy", "Douglas Adams", 432},
};

int main() {
    srand(time(NULL));

    printf("Welcome to the Random Ebook Reader!\n");

    while (1) {
        int book_idx = rand() % sizeof(books) / sizeof(books[0]);
        book_t *current_book = &books[book_idx];

        printf("Currently reading: %s by %s (%d pages)\n", current_book->title, current_book->author, current_book->pages);

        // Simulate turning pages
        for (int i = 0; i < current_book->pages; i++) {
            printf(".");
            sleep(1);
        }

        printf("\nFinished reading %s by %s. Would you like to read another book? (y/n)\n", current_book->title, current_book->author);

        char response = getchar();

        if (response == 'y') {
            book_idx = rand() % sizeof(books) / sizeof(books[0]);
            current_book = &books[book_idx];
            printf("Currently reading: %s by %s (%d pages)\n", current_book->title, current_book->author, current_book->pages);
        } else {
            break;
        }
    }

    return 0;
}