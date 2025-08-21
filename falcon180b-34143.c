//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LEN 50
#define MAX_AUTHOR_LEN 50
#define MAX_GENRE_LEN 30

typedef struct {
    char title[MAX_TITLE_LEN];
    char author[MAX_AUTHOR_LEN];
    char genre[MAX_GENRE_LEN];
    char summary[200];
    int pages;
} Book;

int main() {
    int numBooks = 0;
    Book library[MAX_BOOKS];

    // Initialize library with default values
    for (int i = 0; i < MAX_BOOKS; i++) {
        strcpy(library[i].title, "Untitled");
        strcpy(library[i].author, "Unknown");
        strcpy(library[i].genre, "Undefined");
        strcpy(library[i].summary, "No summary available.");
        library[i].pages = 0;
    }

    // Add books to the library
    addBook(&library[numBooks], "The Great Gatsby", "F. Scott Fitzgerald", "Fiction", "In the Roaring Twenties, a young man named Jay Gatsby is obsessed with winning back his lost love, Daisy Buchanan.");
    numBooks++;

    addBook(&library[numBooks], "To Kill a Mockingbird", "Harper Lee", "Fiction", "Set in the Deep South, this Pulitzer Prize-winning novel explores racial injustice through the eyes of a young girl.");
    numBooks++;

    addBook(&library[numBooks], "1984", "George Orwell", "Science Fiction", "In a dystopian society ruled by Big Brother, one man dares to rebel against the oppressive government.");
    numBooks++;

    // Display all books in the library
    printf("Library:\n");
    for (int i = 0; i < numBooks; i++) {
        printf("Title: %s\n", library[i].title);
        printf("Author: %s\n", library[i].author);
        printf("Genre: %s\n", library[i].genre);
        printf("Summary: %s\n", library[i].summary);
        printf("Pages: %d\n\n", library[i].pages);
    }

    return 0;
}

void addBook(Book *book, char *title, char *author, char *genre, char *summary) {
    strcpy(book->title, title);
    strcpy(book->author, author);
    strcpy(book->genre, genre);
    strcpy(book->summary, summary);
    book->pages = 0;
}