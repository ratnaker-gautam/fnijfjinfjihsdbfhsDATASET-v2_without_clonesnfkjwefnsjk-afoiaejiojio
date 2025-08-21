//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_BOOK_NAME_LEN 100
#define MAX_BOOK_AUTHOR_LEN 100
#define MAX_BOOK_DESCRIPTION_LEN 200

typedef struct {
    char name[MAX_BOOK_NAME_LEN];
    char author[MAX_BOOK_AUTHOR_LEN];
    char description[MAX_BOOK_DESCRIPTION_LEN];
} book_t;

book_t books[MAX_BOOKS];
int num_books = 0;

void add_book(char* name, char* author, char* description) {
    if (num_books >= MAX_BOOKS) {
        printf("Error: Too many books.\n");
        return;
    }
    strncpy(books[num_books].name, name, MAX_BOOK_NAME_LEN);
    strncpy(books[num_books].author, author, MAX_BOOK_AUTHOR_LEN);
    strncpy(books[num_books].description, description, MAX_BOOK_DESCRIPTION_LEN);
    num_books++;
    printf("Book added successfully.\n");
}

void list_books() {
    if (num_books == 0) {
        printf("No books found.\n");
        return;
    }
    printf("List of books:\n");
    for (int i = 0; i < num_books; i++) {
        printf("%d. Name: %s\n", i+1, books[i].name);
        printf("  Author: %s\n", books[i].author);
        printf("  Description: %s\n\n", books[i].description);
    }
}

void search_book(char* keyword) {
    if (num_books == 0) {
        printf("No books found.\n");
        return;
    }
    printf("Search results:\n");
    for (int i = 0; i < num_books; i++) {
        if (strstr(books[i].name, keyword) || strstr(books[i].author, keyword) || strstr(books[i].description, keyword)) {
            printf("%d. Name: %s\n", i+1, books[i].name);
            printf("  Author: %s\n", books[i].author);
            printf("  Description: %s\n\n", books[i].description);
        }
    }
}

int main() {
    add_book("The Great Gatsby", "F. Scott Fitzgerald", "A novel about the American Dream.");
    add_book("To Kill a Mockingbird", "Harper Lee", "A story of racial injustice in the Deep South.");
    add_book("1984", "George Orwell", "A dystopian novel about a totalitarian society.");
    list_books();
    search_book("Fitzgerald");
    return 0;
}