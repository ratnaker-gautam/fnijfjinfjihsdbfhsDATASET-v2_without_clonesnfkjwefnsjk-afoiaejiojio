//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 20

typedef struct {
    char *name;
    char *author;
    char *publisher;
    int year;
} Book;

typedef struct {
    Book book[10];
    int current_index;
} Library;

void init_library(Library *library) {
    int i;
    for (i = 0; i < 10; i++) {
        library->book[i].name = malloc(20 * sizeof(char));
        library->book[i].author = malloc(20 * sizeof(char));
        library->book[i].publisher = malloc(20 * sizeof(char));
        library->book[i].year = 2000;
    }
    library->current_index = 0;
}

void add_book(Library *library, const char *name, const char *author, const char *publisher, int year) {
    int i;
    for (i = 0; i < library->current_index; i++) {
        if (strcmp(library->book[i].name, name) == 0) {
            printf("Error: Book already exists in the library\n");
            return;
        }
    }
    library->book[library->current_index].name = name;
    library->book[library->current_index].author = author;
    library->book[library->current_index].publisher = publisher;
    library->book[library->current_index].year = year;
    library->current_index++;
}

void display_books(Library *library) {
    int i;
    for (i = 0; i < library->current_index; i++) {
        printf("%d. %s by %s (%d)\n", i + 1, library->book[i].name, library->book[i].author, library->book[i].publisher);
    }
}

int main() {
    Library library;
    init_library(&library);

    add_book(&library, "The Great Gatsby", "F. Scott Fitzgerald", "Charles Scribner's Sons (1925)", 1925);
    add_book(&library, "To Kill a Mockingbird", "Harper Lee", "J. B. Lippincott & Co. (1960)", 1960);
    add_book(&library, "The Catcher in the Rye", "J.D. Salinger", "Little, Brown and Company (1951)", 1951);

    display_books(&library);

    return 0;
}