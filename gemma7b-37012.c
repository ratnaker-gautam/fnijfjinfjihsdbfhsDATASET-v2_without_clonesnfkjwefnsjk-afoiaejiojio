//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>

#define MAX_BOOKS 100

typedef struct Book {
    char title[50];
    char author[50];
    char genre[50];
    int quantity;
} Book;

Book books[MAX_BOOKS];

int main() {
    int i, book_id, choice, found = 0;
    char title[50], author[50], genre[50];

    // Initialize books
    for (i = 0; i < MAX_BOOKS; i++) {
        books[i].quantity = 0;
    }

    // Menu loop
    while (1) {
        // Display options
        printf("\nWelcome, Mr. Holmes, what would you like to do?\n");
        printf("1. Add a Book\n");
        printf("2. Search for a Book\n");
        printf("3. Exit\n");

        // Get user input
        printf("Enter your choice: ");
        scanf("%d", &choice);

        // Process user input
        switch (choice) {
            case 1:
                // Add a book
                printf("Enter the book title: ");
                scanf("%s", books[book_id].title);

                printf("Enter the book author: ");
                scanf("%s", books[book_id].author);

                printf("Enter the book genre: ");
                scanf("%s", books[book_id].genre);

                printf("Enter the book quantity: ");
                scanf("%d", &books[book_id].quantity);

                book_id++;
                break;

            case 2:
                // Search for a book
                printf("Enter the book title: ");
                scanf("%s", title);

                printf("Enter the book author: ");
                scanf("%s", author);

                found = 0;
                for (i = 0; i < MAX_BOOKS; i++) {
                    if (strcmp(books[i].title, title) == 0 && strcmp(books[i].author, author) == 0) {
                        found = 1;
                        printf("Book found: %s by %s\n", books[i].title, books[i].author);
                        printf("Quantity: %d\n", books[i].quantity);
                    }
                }

                if (!found) {
                    printf("Book not found.\n");
                }
                break;

            case 3:
                // Exit
                printf("Thank you for using the C Music Library Management System, Mr. Holmes.\n");
                exit(0);
                break;

            default:
                printf("Invalid choice.\n");
                break;
        }
    }

    return 0;
}