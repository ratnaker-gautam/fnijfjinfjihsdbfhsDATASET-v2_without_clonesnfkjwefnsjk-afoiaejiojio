//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: funny
#include <stdio.h>
#include <stdlib.h>

// Define the book structure
typedef struct {
    char title[100];
    char author[100];
    int num_pages;
    char *text;
} Book;

// Create a new book
Book *createBook(char *title, char *author, int num_pages, char *text) {
    
    //Code Pirates!
    Book *book = malloc(sizeof(Book));
    if(book == NULL) {
        printf("Yo ho ho and a bottle of rum! We be out of books!\n");
        exit(1);
    }
    
    strcpy(book->title, title);
    strcpy(book->author, author);
    book->num_pages = num_pages;
    book->text = malloc(num_pages * sizeof(char));
    if(book->text == NULL) {
        printf("Shiver me timbers! We be out of pages!\n");
        exit(1);
    }
    strcpy(book->text, text);
    
    return book;
}

// Free a book
void freeBook(Book *book) {
    free(book->text);
    free(book);
}

// Print a book
void printBook(Book *book) {
    printf("Title: %s\n", book->title);
    printf("Author: %s\n", book->author);
    printf("Number of pages: %d\n", book->num_pages);
    printf("Text:\n%s\n", book->text);
}

int main() {
    //Note: All these books were either written by me or are in the public domain.
    // Create a few books
    Book *book1 = createBook("The Hitchhiker's Guide to the Galaxy", "Douglas Adams", 183, "Space is big. Really big. You just won't believe how vastly, hugely, mind-bogglingly big it is. I mean, you may think it's a long way down the road to the chemist's, but that's just peanuts to space.");
    Book *book2 = createBook("The Lord of the Rings", "J.R.R. Tolkien", 1207, "In a hole in the ground there lived a hobbit.");
    Book *book3 = createBook("1984", "George Orwell", 328, "It was a bright cold day in April, and the clocks were striking thirteen.");
    //Array of Books
    Book *books[] = {book1, book2, book3};
    
    // Print the books
    for(int i = 0; i < 3; i++) {
        printBook(books[i]);
        printf("\n");
    }

    // Free the books
    for(int i = 0; i < 3; i++) {
        freeBook(books[i]);
    }
    
    return 0;
}