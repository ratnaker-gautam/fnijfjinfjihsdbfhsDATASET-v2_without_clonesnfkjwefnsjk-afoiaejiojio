//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ARRAY_SIZE 100

// Structure to represent a book
typedef struct book {
    char title[50];
    char author[50];
    int publicationYear;
} book_t;

// Function to sort an array of books by title
void sort_books_by_title(book_t *books, int numBooks) {
    // Step 1: Create a temporary array to store the books in sorted order
    book_t *temporaryArray = (book_t *)calloc(numBooks, sizeof(book_t));

    // Step 2: Loop through the books and insert them into the temporary array in sorted order
    for (int i = 0; i < numBooks; i++) {
        int j = i;
        while (j > 0 && strcmp(books[j - 1].title, books[j].title) > 0) {
            temporaryArray[j] = books[j - 1];
            j--;
        }
        temporaryArray[j] = books[i];
    }

    // Step 3: Swap the temporary array with the original array
    for (int i = 0; i < numBooks; i++) {
        books[i] = temporaryArray[i];
    }

    free(temporaryArray);
}

int main() {
    // Define an array of books
    book_t books[MAX_ARRAY_SIZE] = {
        {"To Kill a Mockingbird", "Harper Lee", 1960},
        {"Pride and Prejudice", "Jane Austen", 1813},
        {"The Great Gatsby", "F. Scott Fitzgerald", 1925},
        {"The Catcher in the Rye", "J.D. Salinger", 1951},
        {"The Hitchhiker's Guide to the Galaxy", "Douglas Adams", 1979},
    };

    // Sort the array of books by title
    sort_books_by_title(books, sizeof(books) / sizeof(books[0]));

    // Print the sorted array of books
    for (int i = 0; i < sizeof(books) / sizeof(books[0]); i++) {
        printf("%d. %s by %s (%d)\n", i + 1, books[i].title, books[i].author, books[i].publicationYear);
    }

    return 0;
}