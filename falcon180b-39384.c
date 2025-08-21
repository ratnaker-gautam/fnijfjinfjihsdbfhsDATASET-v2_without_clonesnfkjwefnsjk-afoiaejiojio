//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_BOOK_NAME_LENGTH 100
#define MAX_BOOK_AUTHOR_LENGTH 100
#define MAX_BOOK_DESCRIPTION_LENGTH 500
#define MAX_BOOK_CONTENTS_LENGTH 1000000

typedef struct {
    char name[MAX_BOOK_NAME_LENGTH];
    char author[MAX_BOOK_AUTHOR_LENGTH];
    char description[MAX_BOOK_DESCRIPTION_LENGTH];
    char contents[MAX_BOOK_CONTENTS_LENGTH];
} Book;

int numBooks = 0;
Book books[MAX_BOOKS];

void addBook() {
    if (numBooks >= MAX_BOOKS) {
        printf("Sorry, you cannot add more books.\n");
        return;
    }

    printf("Enter book name: ");
    scanf("%s", books[numBooks].name);

    printf("Enter book author: ");
    scanf("%s", books[numBooks].author);

    printf("Enter book description: ");
    scanf("%s", books[numBooks].description);

    printf("Enter book contents: ");
    while (fgets(books[numBooks].contents, MAX_BOOK_CONTENTS_LENGTH, stdin)!= NULL) {
        if (strlen(books[numBooks].contents) >= MAX_BOOK_CONTENTS_LENGTH) {
            printf("Book contents too long.\n");
            exit(1);
        }
    }

    numBooks++;
}

void readBook(int bookIndex) {
    if (bookIndex < 0 || bookIndex >= numBooks) {
        printf("Invalid book index.\n");
        return;
    }

    printf("\n%s\n", books[bookIndex].name);
    printf("Author: %s\n", books[bookIndex].author);
    printf("Description: %s\n", books[bookIndex].description);

    printf("\nBook contents:\n");
    printf("%s", books[bookIndex].contents);
}

int main() {
    int choice, bookIndex;

    printf("Welcome to the Ebook Reader!\n");
    printf("1. Add a book\n");
    printf("2. Read a book\n");
    printf("3. Exit\n");
    printf("Enter your choice: ");

    scanf("%d", &choice);

    switch (choice) {
        case 1:
            addBook();
            break;
        case 2:
            printf("Enter book index: ");
            scanf("%d", &bookIndex);
            readBook(bookIndex);
            break;
        case 3:
            exit(0);
        default:
            printf("Invalid choice.\n");
    }

    return 0;
}