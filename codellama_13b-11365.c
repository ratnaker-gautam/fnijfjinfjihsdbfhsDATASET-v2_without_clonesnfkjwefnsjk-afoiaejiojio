//Code Llama-13B DATASET v1.0 Category: Ebook reader ; Style: high level of detail
/*
 * C Ebook reader example program
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct book {
    char title[100];
    char author[100];
    char genre[100];
    char publisher[100];
    int pages;
    int year;
};

void display_menu(void) {
    printf("Ebook Reader\n");
    printf("===========\n");
    printf("1. Add book\n");
    printf("2. Delete book\n");
    printf("3. Search book\n");
    printf("4. Display all books\n");
    printf("5. Quit\n");
}

void add_book(struct book *book) {
    printf("Enter title: ");
    fgets(book->title, sizeof(book->title), stdin);
    printf("Enter author: ");
    fgets(book->author, sizeof(book->author), stdin);
    printf("Enter genre: ");
    fgets(book->genre, sizeof(book->genre), stdin);
    printf("Enter publisher: ");
    fgets(book->publisher, sizeof(book->publisher), stdin);
    printf("Enter pages: ");
    scanf("%d", &book->pages);
    printf("Enter year: ");
    scanf("%d", &book->year);
}

void delete_book(struct book *books, int num_books) {
    int index;
    printf("Enter index of book to delete: ");
    scanf("%d", &index);
    if (index < num_books) {
        for (int i = index; i < num_books - 1; i++) {
            books[i] = books[i + 1];
        }
    }
}

void search_book(struct book *books, int num_books) {
    int index;
    char search_title[100];
    printf("Enter title of book to search: ");
    fgets(search_title, sizeof(search_title), stdin);
    for (int i = 0; i < num_books; i++) {
        if (strcmp(search_title, books[i].title) == 0) {
            index = i;
            break;
        }
    }
    if (index != -1) {
        printf("Book found at index %d:\n", index);
        printf("Title: %s\n", books[index].title);
        printf("Author: %s\n", books[index].author);
        printf("Genre: %s\n", books[index].genre);
        printf("Publisher: %s\n", books[index].publisher);
        printf("Pages: %d\n", books[index].pages);
        printf("Year: %d\n", books[index].year);
    } else {
        printf("Book not found.\n");
    }
}

void display_books(struct book *books, int num_books) {
    for (int i = 0; i < num_books; i++) {
        printf("Book %d:\n", i);
        printf("Title: %s\n", books[i].title);
        printf("Author: %s\n", books[i].author);
        printf("Genre: %s\n", books[i].genre);
        printf("Publisher: %s\n", books[i].publisher);
        printf("Pages: %d\n", books[i].pages);
        printf("Year: %d\n", books[i].year);
    }
}

int main(void) {
    struct book books[100];
    int num_books = 0;
    int choice;
    while (1) {
        display_menu();
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                add_book(&books[num_books++]);
                break;
            case 2:
                delete_book(books, num_books);
                break;
            case 3:
                search_book(books, num_books);
                break;
            case 4:
                display_books(books, num_books);
                break;
            case 5:
                return 0;
        }
    }
    return 0;
}