//MISTRAL-7B DATASET v1.0 Category: Database simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_BOOKS 100

typedef struct {
    char title[50];
    char author[50];
    char publisher[50];
    int publication_year;
    int is_borrowed;
} Book;

Book database[MAX_BOOKS];
int num_books = 0;

void add_book(char title[], char author[], char publisher[], int publication_year) {
    if (num_books < MAX_BOOKS) {
        strcpy(database[num_books].title, title);
        strcpy(database[num_books].author, author);
        strcpy(database[num_books].publisher, publisher);
        database[num_books].publication_year = publication_year;
        database[num_books].is_borrowed = 0;
        num_books++;
    } else {
        printf("Database is full.\n");
    }
}

void remove_book(int index) {
    if (index >= 0 && index < num_books) {
        memset(&database[index], 0, sizeof(Book));
        num_books--;
    } else {
        printf("Invalid index.\n");
    }
}

void search_book(char title[]) {
    for (int i = 0; i < num_books; i++) {
        if (strcmp(database[i].title, title) == 0) {
            printf("Title: %s\n", database[i].title);
            printf("Author: %s\n", database[i].author);
            printf("Publisher: %s\n", database[i].publisher);
            printf("Publication Year: %d\n", database[i].publication_year);
            printf("Is Borrowed: %d\n", database[i].is_borrowed);
            return;
        }
    }
    printf("Book not found.\n");
}

int main() {
    char title[50], author[50], publisher[50];
    int publication_year, index;

    add_book("The C Programming Language", "Kernighan, Brian W.; Pike, Dennis R.", "Prentice Hall", 1988);
    add_book("The Art of Computer Programming", "Knuth, Donald E.", "Addison-Wesley", 1997);

    search_book("The C Programming Language");

    add_book("Code Complete", "Steve McConnell", "Microsoft Press", 2004);

    printf("Number of books: %d\n", num_books);

    index = 1;
    remove_book(index);

    printf("Number of books after removing one: %d\n", num_books);

    return 0;
}