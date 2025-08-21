//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the book structure
typedef struct book {
    char *title;
    char *author;
    int num_pages;
    float price;
} book;

// Create a new book
book *create_book(char *title, char *author, int num_pages, float price) {
    book *new_book = malloc(sizeof(book));
    new_book->title = malloc(strlen(title) + 1);
    strcpy(new_book->title, title);
    new_book->author = malloc(strlen(author) + 1);
    strcpy(new_book->author, author);
    new_book->num_pages = num_pages;
    new_book->price = price;
    return new_book;
}

// Print the book information
void print_book(book *b) {
    printf("Title: %s\n", b->title);
    printf("Author: %s\n", b->author);
    printf("Number of pages: %d\n", b->num_pages);
    printf("Price: %f\n", b->price);
}

// Free the book memory
void free_book(book *b) {
    free(b->title);
    free(b->author);
    free(b);
}

// Create a new ebook reader
typedef struct ebook_reader {
    char *name;
    int num_books;
    book **books;
} ebook_reader;

// Create a new ebook reader
ebook_reader *create_ebook_reader(char *name) {
    ebook_reader *new_reader = malloc(sizeof(ebook_reader));
    new_reader->name = malloc(strlen(name) + 1);
    strcpy(new_reader->name, name);
    new_reader->num_books = 0;
    new_reader->books = NULL;
    return new_reader;
}

// Add a book to the ebook reader
void add_book(ebook_reader *reader, book *b) {
    reader->books = realloc(reader->books, (reader->num_books + 1) * sizeof(book *));
    reader->books[reader->num_books++] = b;
}

// Print the ebook reader information
void print_ebook_reader(ebook_reader *reader) {
    printf("Name: %s\n", reader->name);
    printf("Number of books: %d\n", reader->num_books);
    for (int i = 0; i < reader->num_books; i++) {
        print_book(reader->books[i]);
        printf("\n");
    }
}

// Free the ebook reader memory
void free_ebook_reader(ebook_reader *reader) {
    for (int i = 0; i < reader->num_books; i++) {
        free_book(reader->books[i]);
    }
    free(reader->books);
    free(reader->name);
    free(reader);
}

int main() {
    // Create a new ebook reader
    ebook_reader *reader = create_ebook_reader("My Ebook Reader");

    // Add some books to the ebook reader
    book *book1 = create_book("The Iliad", "Homer", 683, 12.99);
    add_book(reader, book1);
    book *book2 = create_book("The Odyssey", "Homer", 474, 10.99);
    add_book(reader, book2);
    book *book3 = create_book("The Aeneid", "Virgil", 988, 14.99);
    add_book(reader, book3);

    // Print the ebook reader information
    print_ebook_reader(reader);

    // Free the ebook reader memory
    free_ebook_reader(reader);

    return 0;
}