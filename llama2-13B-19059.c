//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BOOK_SIZE 10000
#define MAX_PAGES 100

// Structure to hold book information
struct Book {
    char title[50];
    char author[50];
    int pages;
    char content[MAX_BOOK_SIZE];
};

// Function to read a book from a file
struct Book read_book(char *file_name) {
    struct Book book;
    FILE *file = fopen(file_name, "r");
    if (file == NULL) {
        printf("Error: Unable to open file %s\n", file_name);
        return book;
    }
    fgets(book.title, 50, file);
    fgets(book.author, 50, file);
    book.pages = atoi(fgets(NULL, 0, file));
    int page_count = 0;
    while (fgets(book.content + page_count * 50, 50, file)) {
        page_count++;
    }
    book.content[page_count * 50] = '\0';
    fclose(file);
    return book;
}

// Function to display a book
void display_book(struct Book book) {
    printf("Book Title: %s\n", book.title);
    printf("Book Author: %s\n", book.author);
    printf("Page Count: %d\n", book.pages);
    int page = 0;
    while (page < book.pages) {
        printf("%s\n", book.content + page * 50);
        page++;
    }
}

// Function to turn pages
void turn_page(struct Book book, int direction) {
    int new_page = book.pages + direction;
    if (new_page < 0) {
        new_page = 0;
    } else if (new_page >= book.pages) {
        new_page = book.pages - 1;
    }
    display_book(book);
    printf("Page %d of %d\n", new_page + 1, book.pages);
}

int main() {
    struct Book book = read_book("adventures.txt");
    display_book(book);
    printf("Welcome to the Retro eBook Reader! What would you like to do?\n");
    printf("1. Turn page forward\n");
    printf("2. Turn page backward\n");
    printf("3. Quit\n");
    int choice = getchar();
    while (choice != '3') {
        switch (choice) {
            case '1':
                turn_page(book, 1);
                break;
            case '2':
                turn_page(book, -1);
                break;
        }
        printf("Welcome to the Retro eBook Reader! What would you like to do?\n");
        printf("1. Turn page forward\n");
        printf("2. Turn page backward\n");
        printf("3. Quit\n");
        choice = getchar();
    }
    return 0;
}