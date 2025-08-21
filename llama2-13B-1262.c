//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define a struct for a book
typedef struct {
    char title[50];
    char author[50];
    int year;
} book_t;

// Define a function to create a new book
book_t* create_book(char* title, char* author, int year) {
    book_t* new_book = (book_t*) malloc(sizeof(book_t));
    strcpy(new_book->title, title);
    strcpy(new_book->author, author);
    new_book->year = year;
    return new_book;
}

// Define a function to print a book
void print_book(book_t* book) {
    printf("Book Title: %s\n", book->title);
    printf("Book Author: %s\n", book->author);
    printf("Book Year: %d\n", book->year);
}

// Define a function to sort books by title
void sort_books_by_title(book_t** books, int count) {
    int i, j, min_index;
    for (i = 0; i < count - 1; i++) {
        for (j = i + 1; j < count; j++) {
            if (strcmp(books[i]->title, books[j]->title) > 0) {
                min_index = i;
                break;
            }
        }
        if (min_index != i) {
            swap_books(books, min_index, i);
        }
    }
}

// Define a function to swap two books
void swap_books(book_t** books, int i, int j) {
    book_t* temp = books[i];
    books[i] = books[j];
    books[j] = temp;
}

int main() {
    book_t* books[5];
    int i, count = 0;

    // Create some books
    books[0] = create_book("To Kill a Mockingbird", "Harper Lee", 1960);
    books[1] = create_book("The Great Gatsby", "F. Scott Fitzgerald", 1925);
    books[2] = create_book("Pride and Prejudice", "Jane Austen", 1813);
    books[3] = create_book("The Catcher in the Rye", "J.D. Salinger", 1951);
    books[4] = create_book("1984", "George Orwell", 1949);

    // Print the books in a random order
    for (i = 0; i < 5; i++) {
        print_book(books[i]);
        printf("\n");
    }

    // Sort the books by title
    sort_books_by_title(books, 5);

    // Print the sorted books
    for (i = 0; i < 5; i++) {
        print_book(books[i]);
        printf("\n");
    }

    return 0;
}