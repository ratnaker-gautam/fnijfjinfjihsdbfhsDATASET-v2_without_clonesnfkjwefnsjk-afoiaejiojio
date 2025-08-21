//Code Llama-13B DATASET v1.0 Category: Ebook reader ; Style: grateful
// Ebook Reader Program
#include <stdio.h>
#include <string.h>

// Struct for book information
struct Book {
    char title[50];
    char author[50];
    int page_count;
};

// Struct for bookshelf information
struct Bookshelf {
    struct Book books[100];
    int num_books;
};

// Function to add a book to the bookshelf
void add_book(struct Bookshelf *bookshelf, struct Book book) {
    bookshelf->books[bookshelf->num_books] = book;
    bookshelf->num_books++;
}

// Function to remove a book from the bookshelf
void remove_book(struct Bookshelf *bookshelf, int index) {
    for (int i = index; i < bookshelf->num_books - 1; i++) {
        bookshelf->books[i] = bookshelf->books[i + 1];
    }
    bookshelf->num_books--;
}

// Function to print the books on the bookshelf
void print_books(struct Bookshelf bookshelf) {
    for (int i = 0; i < bookshelf.num_books; i++) {
        printf("%s by %s (%d pages)\n", bookshelf.books[i].title, bookshelf.books[i].author, bookshelf.books[i].page_count);
    }
}

int main() {
    // Initialize the bookshelf
    struct Bookshelf bookshelf = {0};

    // Add some books to the bookshelf
    add_book(&bookshelf, (struct Book){"The Great Gatsby", "F. Scott Fitzgerald", 224});
    add_book(&bookshelf, (struct Book){"To Kill a Mockingbird", "Harper Lee", 320});
    add_book(&bookshelf, (struct Book){"1984", "George Orwell", 432});
    add_book(&bookshelf, (struct Book){"The Catcher in the Rye", "J.D. Salinger", 224});

    // Print the books on the bookshelf
    print_books(bookshelf);

    // Remove a book from the bookshelf
    remove_book(&bookshelf, 2);

    // Print the books on the bookshelf again
    print_books(bookshelf);

    return 0;
}