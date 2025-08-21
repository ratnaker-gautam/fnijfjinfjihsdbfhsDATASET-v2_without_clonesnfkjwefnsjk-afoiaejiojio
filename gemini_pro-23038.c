//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the library structure
typedef struct library {
    char *name;
    int num_books;
    int num_borrowed;
} library_t;

// Define the book structure
typedef struct book {
    char *title;
    char *author;
    int borrowed;
} book_t;

// Define the thread function
void *thread_func(void *arg) {
    // Get the library from the argument
    library_t *library = (library_t *)arg;

    // Print the library information
    printf("Library: %s\n", library->name);
    printf("Number of books: %d\n", library->num_books);
    printf("Number of borrowed books: %d\n", library->num_borrowed);

    // Return NULL to indicate success
    return NULL;
}

// Main function
int main() {
    // Create a library
    library_t library = {
        .name = "My Library",
        .num_books = 100,
        .num_borrowed = 20
    };

    // Create a book
    book_t book = {
        .title = "My Book",
        .author = "My Author",
        .borrowed = 1
    };

    // Create a thread to print the library information
    pthread_t thread;
    pthread_create(&thread, NULL, thread_func, &library);

    // Join the thread
    pthread_join(thread, NULL);

    // Print the book information
    printf("\nBook: %s\n", book.title);
    printf("Author: %s\n", book.author);
    printf("Borrowed: %d\n", book.borrowed);

    return 0;
}