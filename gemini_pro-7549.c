//GEMINI-pro DATASET v1.0 Category: File handling ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a custom data type for a book
typedef struct {
    char title[100];
    char author[100];
    int year;
} Book;

// Function to compare two books by title
int compareBooks(const void *a, const void *b) {
    const Book *book1 = (const Book *)a;
    const Book *book2 = (const Book *)b;
    return strcmp(book1->title, book2->title);
}

int main() {
    // Initialize an array of books
    Book books[] = {
        {"The Catcher in the Rye", "J.D. Salinger", 1951},
        {"The Great Gatsby", "F. Scott Fitzgerald", 1925},
        {"1984", "George Orwell", 1949},
        {"To Kill a Mockingbird", "Harper Lee", 1960},
        {"Pride and Prejudice", "Jane Austen", 1813}
    };

    // Get the number of books in the array
    int numBooks = sizeof(books) / sizeof(books[0]);

    // Sort the books by title using the qsort function
    qsort(books, numBooks, sizeof(Book), compareBooks);

    // Open a file for writing
    FILE *fp = fopen("books.txt", "w");
    if (fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Write the sorted books to the file
    for (int i = 0; i < numBooks; i++) {
        fprintf(fp, "%s by %s (%d)\n", books[i].title, books[i].author, books[i].year);
    }

    // Close the file
    fclose(fp);

    return EXIT_SUCCESS;
}