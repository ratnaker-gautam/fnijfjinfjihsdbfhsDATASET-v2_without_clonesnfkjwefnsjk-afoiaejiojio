//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LEN 100
#define MAX_AUTHOR_LEN 100
#define MAX_PAGES 1000

typedef struct {
    char title[MAX_TITLE_LEN];
    char author[MAX_AUTHOR_LEN];
    int pages;
} Book;

void addBook(Book books[], int numBooks) {
    printf("Enter book title: ");
    scanf("%s", books[numBooks].title);

    printf("Enter book author: ");
    scanf("%s", books[numBooks].author);

    printf("Enter number of pages: ");
    scanf("%d", &books[numBooks].pages);

    numBooks++;
}

void displayBooks(Book books[], int numBooks) {
    printf("\nBook List:\n");

    for (int i = 0; i < numBooks; i++) {
        printf("%d. %s by %s (%d pages)\n", i+1, books[i].title, books[i].author, books[i].pages);
    }
}

void searchBook(Book books[], int numBooks, char searchTerm[]) {
    int found = 0;

    printf("\nSearch Results:\n");

    for (int i = 0; i < numBooks; i++) {
        if (strstr(books[i].title, searchTerm) || strstr(books[i].author, searchTerm)) {
            printf("%d. %s by %s (%d pages)\n", i+1, books[i].title, books[i].author, books[i].pages);
            found = 1;
        }
    }

    if (!found) {
        printf("No results found.\n");
    }
}

int main() {
    Book books[MAX_BOOKS];
    int numBooks = 0;

    printf("Welcome to the Ebook Reader!\n");

    while (numBooks < MAX_BOOKS) {
        printf("\nWhat would you like to do?\n");
        printf("1. Add a book\n");
        printf("2. Display book list\n");
        printf("3. Search for a book\n");
        printf("4. Exit\n");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addBook(books, numBooks);
                break;
            case 2:
                displayBooks(books, numBooks);
                break;
            case 3:
                char searchTerm[MAX_TITLE_LEN];
                printf("Enter search term: ");
                scanf("%s", searchTerm);

                searchBook(books, numBooks, searchTerm);
                break;
            case 4:
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}