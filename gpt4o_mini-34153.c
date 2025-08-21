//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define TITLE_LENGTH 100
#define AUTHOR_LENGTH 100

typedef struct {
    int id;
    char title[TITLE_LENGTH];
    char author[AUTHOR_LENGTH];
} Book;

typedef struct {
    Book books[MAX_RECORDS];
    int count;
} Library;

void initialize_library(Library *lib) {
    lib->count = 0;
}

int add_book(Library *lib, int id, const char *title, const char *author) {
    if (lib->count >= MAX_RECORDS) {
        printf("Library is full!\n");
        return -1;
    }
    lib->books[lib->count].id = id;
    strncpy(lib->books[lib->count].title, title, TITLE_LENGTH);
    strncpy(lib->books[lib->count].author, author, AUTHOR_LENGTH);
    lib->count++;
    return 0;
}

int compare_books(const void *a, const void *b) {
    return strcmp(((Book *)a)->title, ((Book *)b)->title);
}

void sort_books(Library *lib) {
    qsort(lib->books, lib->count, sizeof(Book), compare_books);
}

void print_books(const Library *lib) {
    printf("Books in library:\n");
    for (int i = 0; i < lib->count; i++) {
        printf("ID: %d, Title: %s, Author: %s\n", lib->books[i].id, lib->books[i].title, lib->books[i].author);
    }
}

Book* binary_search(const Library *lib, const char *title) {
    int left = 0;
    int right = lib->count - 1;
    
    while (left <= right) {
        int mid = left + (right - left) / 2;
        int cmp = strcmp(lib->books[mid].title, title);

        if (cmp == 0) {
            return &lib->books[mid];
        } else if (cmp < 0) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return NULL;
}

int main() {
    Library lib;
    initialize_library(&lib);

    add_book(&lib, 1, "The Catcher in the Rye", "J.D. Salinger");
    add_book(&lib, 2, "To Kill a Mockingbird", "Harper Lee");
    add_book(&lib, 3, "1984", "George Orwell");
    add_book(&lib, 4, "Pride and Prejudice", "Jane Austen");
    add_book(&lib, 5, "The Great Gatsby", "F. Scott Fitzgerald");

    printf("Before sorting:\n");
    print_books(&lib);

    sort_books(&lib);
    printf("\nAfter sorting:\n");
    print_books(&lib);

    const char *search_title = "1984";
    Book *found_book = binary_search(&lib, search_title);
    if (found_book) {
        printf("\nFound book:\nID: %d, Title: %s, Author: %s\n", found_book->id, found_book->title, found_book->author);
    } else {
        printf("\nBook titled '%s' not found in the library.\n", search_title);
    }

    return 0;
}