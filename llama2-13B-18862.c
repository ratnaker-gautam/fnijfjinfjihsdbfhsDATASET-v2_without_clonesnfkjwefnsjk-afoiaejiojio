//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BOOK_SIZE 1024
#define MAX_PAGES 100

typedef struct {
    char title[50];
    char author[50];
    char text[MAX_BOOK_SIZE];
    int pages;
} Book;

Book current_book;
int current_page = 0;

void init_book(Book *book) {
    strcpy(book->title, "Untitled");
    strcpy(book->author, "Anonymous");
    book->text[0] = '\0';
    book->pages = 0;
}

void add_page(Book *book) {
    char *new_text = malloc(100);
    gets(new_text); // read a line of text from the user
    strcat(book->text, new_text);
    book->pages++;
}

void next_page(Book *book) {
    if (current_page < book->pages) {
        current_page++;
        printf("Page %d: %s\n", current_page, book->text + current_page * 100);
    }
}

int main() {
    Book book;
    init_book(&book);

    while (1) {
        printf("What's the title of your book? ");
        gets(book.title);
        strcpy(book.author, "Anonymous");

        // Add pages to the book
        do {
            add_page(&book);
        } while (strcmp(book.title, "The End") != 0);

        // Move to the next page
        next_page(&book);

        // Display the current page
        printf("Page %d: %s\n", current_page, book.text + current_page * 100);

        // Ask the user if they want to continue
        printf("Do you want to continue? (y/n) ");
        char answer;
        scanf(" %c", &answer);
        if (answer == 'n') break;
    }

    return 0;
}