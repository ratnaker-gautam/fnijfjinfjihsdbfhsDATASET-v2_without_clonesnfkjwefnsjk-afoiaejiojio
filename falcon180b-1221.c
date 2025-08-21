//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: active
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of books that can be stored in the library
#define MAX_BOOKS 100

// Define the structure of a book
typedef struct {
    char title[100];
    char author[100];
    int pages;
} Book;

// Define the structure of an ebook reader
typedef struct {
    char name[100];
    int age;
    int num_books;
    Book books[MAX_BOOKS];
} EbookReader;

// Function to add a book to the ebook reader's library
void addBook(EbookReader* reader, char* title, char* author, int pages) {
    if (reader->num_books >= MAX_BOOKS) {
        printf("Library is full. Cannot add more books.\n");
        return;
    }
    strcpy(reader->books[reader->num_books].title, title);
    strcpy(reader->books[reader->num_books].author, author);
    reader->books[reader->num_books].pages = pages;
    reader->num_books++;
    printf("Book added to library: %s by %s (%d pages)\n", title, author, pages);
}

// Function to display the ebook reader's library
void displayLibrary(EbookReader* reader) {
    printf("Library of %s:\n", reader->name);
    for (int i = 0; i < reader->num_books; i++) {
        printf("%d. %s by %s (%d pages)\n", i+1, reader->books[i].title, reader->books[i].author, reader->books[i].pages);
    }
}

// Function to search for a book in the ebook reader's library
int searchLibrary(EbookReader* reader, char* title) {
    for (int i = 0; i < reader->num_books; i++) {
        if (strcmp(reader->books[i].title, title) == 0) {
            return i;
        }
    }
    return -1;
}

// Main function
int main() {
    EbookReader reader;
    strcpy(reader.name, "John Doe");
    reader.age = 25;
    reader.num_books = 0;

    // Add some books to the library
    addBook(&reader, "The Great Gatsby", "F. Scott Fitzgerald", 180);
    addBook(&reader, "To Kill a Mockingbird", "Harper Lee", 281);
    addBook(&reader, "1984", "George Orwell", 328);

    // Display the library
    displayLibrary(&reader);

    // Search for a book
    int index = searchLibrary(&reader, "To Kill a Mockingbird");
    if (index!= -1) {
        printf("Book found at index %d\n", index);
    } else {
        printf("Book not found\n");
    }

    return 0;
}