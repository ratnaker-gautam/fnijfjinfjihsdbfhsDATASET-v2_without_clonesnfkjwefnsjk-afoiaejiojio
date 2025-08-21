//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 50
#define MAX_TITLE_LENGTH 100
#define MAX_AUTHOR_LENGTH 50
#define MAX_PAGES 1000

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char author[MAX_AUTHOR_LENGTH];
    int pages;
} book;

book library[MAX_BOOKS];
int num_books;

void add_book() {
    if (num_books >= MAX_BOOKS) {
        printf("Library is full.\n");
        return;
    }

    printf("Enter book title: ");
    scanf("%s", library[num_books].title);

    printf("Enter book author: ");
    scanf("%s", library[num_books].author);

    printf("Enter number of pages: ");
    scanf("%d", &library[num_books].pages);

    num_books++;
}

void display_books() {
    printf("Library contains %d books:\n", num_books);

    for (int i = 0; i < num_books; i++) {
        printf("%d. %s by %s (%d pages)\n", i+1, library[i].title, library[i].author, library[i].pages);
    }
}

void search_book_by_author(char* author) {
    int found = 0;

    for (int i = 0; i < num_books; i++) {
        if (strcmp(library[i].author, author) == 0) {
            printf("Book found: %s by %s (%d pages)\n", library[i].title, library[i].author, library[i].pages);
            found = 1;
        }
    }

    if (!found) {
        printf("Book not found.\n");
    }
}

int main() {
    num_books = 0;

    while (1) {
        printf("1. Add book\n2. Display library\n3. Search book by author\n4. Exit\n");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_book();
                break;
            case 2:
                display_books();
                break;
            case 3:
                char author[MAX_AUTHOR_LENGTH];
                printf("Enter author name: ");
                scanf("%s", author);
                search_book_by_author(author);
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}