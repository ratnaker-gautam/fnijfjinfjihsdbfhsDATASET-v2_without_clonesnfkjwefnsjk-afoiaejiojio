//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Structure to store book information
struct book {
    int id;
    char title[50];
    char author[50];
    int publication_year;
    int num_copies;
};

// Function to create a new book
struct book *new_book(int id, char *title, char *author, int publication_year, int num_copies) {
    struct book *book = (struct book *)malloc(sizeof(struct book));
    book->id = id;
    strcpy(book->title, title);
    strcpy(book->author, author);
    book->publication_year = publication_year;
    book->num_copies = num_copies;
    return book;
}

// Function to borrow a book
struct book *borrow_book(struct book *book) {
    // Check if the book is available
    if (book->num_copies > 0) {
        // Decrease the number of copies available
        book->num_copies--;
        return book;
    } else {
        // Book is not available, return NULL
        return NULL;
    }
}

// Function to return a book
struct book *return_book(struct book *book) {
    // Increase the number of copies available
    book->num_copies++;
    return book;
}

// Function to display the list of books
void display_books(struct book *books) {
    int i;
    for (i = 0; i < books->num_copies; i++) {
        printf("%d. %s by %s (%d)\n", i + 1, books->title, books->author, books->publication_year);
    }
}

// Function to simulate the library management system
void simulate_library(struct book *books) {
    int user_input;
    char user_command[50];

    while (1) {
        // Display the list of books
        display_books(books);

        // Ask the user for their command
        printf("Enter a command (b for borrow, r for return, q to quit): ");
        fgets(user_command, 50, stdin);

        // Parse the user's command
        if (strcmp(user_command, "b") == 0) {
            // Borrow a book
            struct book *borrowed_book = borrow_book(books);
            if (borrowed_book != NULL) {
                printf("You have borrowed %s by %s (%d)\n", borrowed_book->title, borrowed_book->author, borrowed_book->publication_year);
            } else {
                printf("There are no books available to borrow.\n");
            }
        } else if (strcmp(user_command, "r") == 0) {
            // Return a book
            struct book *returned_book = return_book(books);
            if (returned_book != NULL) {
                printf("You have returned %s by %s (%d)\n", returned_book->title, returned_book->author, returned_book->publication_year);
            } else {
                printf("You do not have any books to return.\n");
            }
        } else if (strcmp(user_command, "q") == 0) {
            // Quit the program
            break;
        } else {
            // Invalid command, print an error message
            printf("Invalid command. Please enter a b, r, or q to quit.\n");
        }
    }
}

int main() {
    struct book books[5] = {
        {1, "The Great Gatsby", "F. Scott Fitzgerald", 1925, 5},
        {2, "To Kill a Mockingbird", "Harper Lee", 1960, 3},
        {3, "Pride and Prejudice", "Jane Austen", 1813, 2},
        {4, "The Catcher in the Rye", "J.D. Salinger", 1951, 4},
        {5, "The Hitchhiker's Guide to the Galaxy", "Douglas Adams", 1979, 1}
    };

    simulate_library(books);

    return 0;
}