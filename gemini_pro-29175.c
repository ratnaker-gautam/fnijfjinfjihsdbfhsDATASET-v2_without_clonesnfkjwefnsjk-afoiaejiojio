//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of books in the library
#define MAX_BOOKS 10000

// Define the structure of a book
typedef struct book {
    char title[100];
    char author[100];
    int year;
} book;

// Define the library as an array of books
book library[MAX_BOOKS];

// Initialize the random number generator
void init_random() {
    srand(time(NULL));
}

// Generate a random library of books
void generate_library() {
    for (int i = 0; i < MAX_BOOKS; i++) {
        // Generate a random title
        sprintf(library[i].title, "Book %d", i);

        // Generate a random author
        sprintf(library[i].author, "Author %d", i);

        // Generate a random year
        library[i].year = rand() % 100 + 1900;
    }
}

// Print the library
void print_library() {
    for (int i = 0; i < MAX_BOOKS; i++) {
        printf("Book %d:\n", i);
        printf("Title: %s\n", library[i].title);
        printf("Author: %s\n", library[i].author);
        printf("Year: %d\n\n", library[i].year);
    }
}

// Search the library for a book by title
int search_library_by_title(char *title) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (strcmp(library[i].title, title) == 0) {
            return i;
        }
    }

    return -1;
}

int main() {
    // Initialize the random number generator
    init_random();

    // Generate a random library of books
    generate_library();

    // Print the library
    print_library();

    // Search the library for a book by title
    char *title = "Book 5000";
    int index = search_library_by_title(title);

    if (index == -1) {
        printf("Book not found.\n");
    } else {
        printf("Book found at index %d.\n", index);
    }

    return 0;
}