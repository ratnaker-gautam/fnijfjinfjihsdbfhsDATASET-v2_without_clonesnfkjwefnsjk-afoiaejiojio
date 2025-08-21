//MISTRAL-7B DATASET v1.0 Category: Data structures visualization ; Style: medieval
#include <stdio.h>
#include <string.h>

#define MAX_BOOKS 10
#define MAX_CHARS 50
#define MAX_PAGES 1000

// Book structure definition
typedef struct {
    char title[MAX_CHARS];
    char author[MAX_CHARS];
    int pages;
} Book;

// Function to print a book in a medieval style
void print_book(const Book* book) {
    printf("\n---------------------\n");
    printf("|   Title   |   Author | \n");
    printf("|------------|----------|\n");
    printf("| %-*s | %-*s |\n", (int)(MAX_CHARS/2)-strlen(book->title)/2, book->title, (int)(MAX_CHARS/2)-strlen(book->author)/2, book->author);
    printf("|------------|----------|\n");
    printf("| %d pages  |          |\n", book->pages);
    printf("---------------------\n");
}

// Function to create a new book
Book create_book(const char* title, const char* author, int pages) {
    Book new_book = {0};
    strncpy(new_book.title, title, MAX_CHARS);
    strncpy(new_book.author, author, MAX_CHARS);
    new_book.pages = pages;
    return new_book;
}

// Array of books
Book library[MAX_BOOKS];

int main() {
    // Add some books to the library
    library[0] = create_book("The Canterbury Tales", "Geoffrey Chaucer", 42000 / 100);
    library[1] = create_book("Beowulf", "Anonymous", 3183);
    library[2] = create_book("Morte D'Arthur", "Sir Thomas Malory", 2880);

    // Print the library in a medieval style
    for (int i = 0; i < 3; i++) {
        print_book(&library[i]);
    }

    return 0;
}