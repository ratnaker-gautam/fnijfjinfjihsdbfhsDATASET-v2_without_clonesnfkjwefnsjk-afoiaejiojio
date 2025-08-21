//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define TITLE_LENGTH 100
#define AUTHOR_LENGTH 100

typedef struct {
    char title[TITLE_LENGTH];
    char author[AUTHOR_LENGTH];
} Book;

typedef struct {
    int index;
    Book *book;
} IndexEntry;

typedef struct {
    IndexEntry entries[MAX_BOOKS];
    int count;
} Index;

// Function prototypes
void add_book(Book books[], Index *index, int *book_count, const char *title, const char *author);
void search_by_title(Index *index, const char *title, Book books[]);
void display_books(Book books[], int count);
void initialize_index(Index *index);

int main() {
    Book books[MAX_BOOKS];
    Index index;
    int book_count = 0;

    initialize_index(&index);

    add_book(books, &index, &book_count, "The Great Gatsby", "F. Scott Fitzgerald");
    add_book(books, &index, &book_count, "1984", "George Orwell");
    add_book(books, &index, &book_count, "To Kill a Mockingbird", "Harper Lee");
    add_book(books, &index, &book_count, "Pride and Prejudice", "Jane Austen");

    printf("Books in the database:\n");
    display_books(books, book_count);

    printf("\nSearching for '1984':\n");
    search_by_title(&index, "1984", books);

    return 0;
}

void add_book(Book books[], Index *index, int *book_count, const char *title, const char *author) {
    if (*book_count >= MAX_BOOKS) {
        printf("Database is full. Cannot add more books.\n");
        return;
    }

    // Add book details
    strcpy(books[*book_count].title, title);
    strcpy(books[*book_count].author, author);

    // Add entry to index
    index->entries[index->count].index = *book_count;
    index->entries[index->count].book = &books[*book_count];
    index->count++;

    (*book_count)++;
}

void search_by_title(Index *index, const char *title, Book books[]) {
    for (int i = 0; i < index->count; i++) {
        if (strcmp(index->entries[i].book->title, title) == 0) {
            printf("Book found: '%s' by '%s'\n", books[index->entries[i].index].title, books[index->entries[i].index].author);
            return;
        }
    }
    printf("Book titled '%s' not found in the database.\n", title);
}

void display_books(Book books[], int count) {
    for (int i = 0; i < count; i++) {
        printf("Book %d: '%s' by '%s'\n", i + 1, books[i].title, books[i].author);
    }
}

void initialize_index(Index *index) {
    index->count = 0;
}