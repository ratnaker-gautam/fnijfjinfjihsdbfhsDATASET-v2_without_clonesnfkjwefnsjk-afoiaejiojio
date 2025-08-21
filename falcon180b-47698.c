//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_BOOK_NAME_LENGTH 100
#define MAX_BOOK_AUTHOR_LENGTH 100
#define MAX_BOOK_SEARCH_RESULTS 10
#define MAX_BOOK_DISPLAY_LINES 5

typedef struct {
    char book_name[MAX_BOOK_NAME_LENGTH];
    char book_author[MAX_BOOK_AUTHOR_LENGTH];
    int num_pages;
} Book;

int num_books = 0;
Book books[MAX_BOOKS];

void add_book(char* name, char* author, int pages) {
    if (num_books >= MAX_BOOKS) {
        printf("Error: Cannot add more books.\n");
        return;
    }
    strcpy(books[num_books].book_name, name);
    strcpy(books[num_books].book_author, author);
    books[num_books].num_pages = pages;
    num_books++;
}

void display_books() {
    printf("\nBooks:\n");
    for (int i = 0; i < num_books; i++) {
        printf("%d. %s by %s (%d pages)\n", i+1, books[i].book_name, books[i].book_author, books[i].num_pages);
    }
}

void search_books(char* query) {
    int num_results = 0;
    for (int i = 0; i < num_books; i++) {
        if (strstr(books[i].book_name, query)!= NULL || strstr(books[i].book_author, query)!= NULL) {
            printf("%s\n", books[i].book_name);
            num_results++;
            if (num_results >= MAX_BOOK_SEARCH_RESULTS) {
                break;
            }
        }
    }
    if (num_results == 0) {
        printf("No results found.\n");
    }
}

int main() {
    add_book("The Catcher in the Rye", "J.D. Salinger", 277);
    add_book("To Kill a Mockingbird", "Harper Lee", 281);
    add_book("Pride and Prejudice", "Jane Austen", 279);
    add_book("1984", "George Orwell", 328);
    add_book("The Great Gatsby", "F. Scott Fitzgerald", 180);
    display_books();
    search_books("Salinger");
    search_books("Austen");
    return 0;
}