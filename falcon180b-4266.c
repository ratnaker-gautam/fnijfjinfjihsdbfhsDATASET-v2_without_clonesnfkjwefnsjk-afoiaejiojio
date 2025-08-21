//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: puzzling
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

void add_book(Book* books, int num_books) {
    printf("Enter book title: ");
    scanf("%s", books[num_books].title);
    printf("Enter book author: ");
    scanf("%s", books[num_books].author);
    printf("Enter number of pages: ");
    scanf("%d", &books[num_books].pages);
    printf("\n");
}

void display_books(Book* books, int num_books) {
    printf("Book Title\tAuthor\tPages\n");
    for (int i = 0; i < num_books; i++) {
        printf("%s\t%s\t%d\n", books[i].title, books[i].author, books[i].pages);
    }
}

void search_book_by_title(Book* books, int num_books, char* search_title) {
    printf("Search results for '%s':\n", search_title);
    for (int i = 0; i < num_books; i++) {
        if (strcmp(books[i].title, search_title) == 0) {
            printf("%s\t%s\t%d\n", books[i].title, books[i].author, books[i].pages);
        }
    }
}

int main() {
    Book books[MAX_BOOKS];
    int num_books = 0;

    while (num_books < MAX_BOOKS) {
        printf("1. Add book\n2. Display all books\n3. Search by title\n4. Exit\n");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_book(books, num_books);
                num_books++;
                break;
            case 2:
                display_books(books, num_books);
                break;
            case 3:
                char search_title[MAX_TITLE_LEN];
                printf("Enter title to search: ");
                scanf("%s", search_title);
                search_book_by_title(books, num_books, search_title);
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}