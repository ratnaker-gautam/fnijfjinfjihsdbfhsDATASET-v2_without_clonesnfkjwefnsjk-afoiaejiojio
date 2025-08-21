//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct book {
    char title[80];
    char author[80];
    int pages;
    float price;
};

void print_book(struct book book) {
    printf("Title: %s\n", book.title);
    printf("Author: %s\n", book.author);
    printf("Pages: %d\n", book.pages);
    printf("Price: $%.2f\n\n", book.price);
}

int main() {
    // Create a library of books
    struct book library[] = {
        {"The Hitchhiker's Guide to the Galaxy", "Douglas Adams", 184, 12.99},
        {"The Lord of the Rings", "J.R.R. Tolkien", 1207, 30.99},
        {"Pride and Prejudice", "Jane Austen", 279, 10.99},
        {"To Kill a Mockingbird", "Harper Lee", 324, 15.99},
        {"The Great Gatsby", "F. Scott Fitzgerald", 180, 14.99}
    };

    // Get the user's input
    int choice;
    do {
        printf("\nWelcome to the Retro E-Book Reader!\n");
        printf("1. List all books\n");
        printf("2. Read a book\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        // Process the user's choice
        switch (choice) {
            case 1:
                // List all books
                for (int i = 0; i < sizeof(library) / sizeof(library[0]); i++) {
                    printf("%d. ", i + 1);
                    print_book(library[i]);
                }
                break;
            case 2:
                // Read a book
                int book_number;
                printf("Enter the number of the book you want to read: ");
                scanf("%d", &book_number);

                if (book_number >= 1 && book_number <= sizeof(library) / sizeof(library[0])) {
                    // Print the book
                    print_book(library[book_number - 1]);
                } else {
                    printf("Invalid book number.\n");
                }
                break;
            case 3:
                // Exit the program
                printf("Thank you for using the Retro E-Book Reader!\n");
                break;
            default:
                // Invalid choice
                printf("Invalid choice.\n");
        }
    } while (choice != 3);

    return 0;
}