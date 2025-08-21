//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: safe
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <sys/mman.h>

#define BUFFER_SIZE 4096
#define MAX_FILE_SIZE 100000
#define PAGE_SIZE 512

typedef struct {
    char *name;
    char *author;
    char *publisher;
    int year;
    int pages;
} book_info_t;

book_info_t books[5];

void load_books(void) {
    books[0].name = "The Great Gatsby";
    books[0].author = "F. Scott Fitzgerald";
    books[0].publisher = "Charles Scribner's Sons";
    books[0].year = 1925;
    books[0].pages = 200;

    books[1].name = "To Kill a Mockingbird";
    books[1].author = "Harper Lee";
    books[1].publisher = "J. B. Lippincott & Co.";
    books[1].year = 1960;
    books[1].pages = 300;

    books[2].name = "Pride and Prejudice";
    books[2].author = "Jane Austen";
    books[2].publisher = "Penguin Books";
    books[2].year = 1813;
    books[2].pages = 350;

    books[3].name = "The Catcher in the Rye";
    books[3].author = "J.D. Salinger";
    books[3].publisher = "Little, Brown and Company";
    books[3].year = 1951;
    books[3].pages = 200;

    books[4].name = "1984";
    books[4].author = "George Orwell";
    books[4].publisher = "Secker and Warburg";
    books[4].year = 1949;
    books[4].pages = 300;
}

void display_book(book_info_t book) {
    printf("Book: %s\n", book.name);
    printf("Author: %s\n", book.author);
    printf("Publisher: %s\n", book.publisher);
    printf("Year: %d\n", book.year);
    printf("Pages: %d\n", book.pages);
}

void read_book(int index) {
    FILE *file = fopen(books[index].name, "r");
    char buffer[BUFFER_SIZE];
    int bytes_read;

    // Read the book file
    while ((bytes_read = fread(buffer, 1, BUFFER_SIZE, file)) > 0) {
        printf("%s", buffer);
    }

    fclose(file);
}

int main(void) {
    load_books();

    // Display the first book
    display_book(books[0]);

    // Read the first book
    read_book(0);

    return 0;
}