//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: authentic
#include <stdio.h>
#include <stdlib.h>

// Structure to represent a book
struct book {
    char title[50];
    char author[50];
    int publicationYear;
    int numberOfCopies;
};

// Function to print the details of a book
void printBook(struct book *book) {
    printf("Title: %s\nAuthor: %s\nPublication Year: %d\nNumber of Copies: %d\n", book->title, book->author, book->publicationYear, book->numberOfCopies);
}

// Function to search for a book in the library
int searchBook(struct book *books, int numBooks, char searchTerm[]) {
    int i;
    for (i = 0; i < numBooks; i++) {
        if (strcmp(books[i].title, searchTerm) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to add a book to the library
void addBook(struct book *books, int *numBooks, char title[50], char author[50], int publicationYear, int numberOfCopies) {
    int i;
    for (i = 0; i < *numBooks; i++) {
        if (strcmp(books[i].title, title) > 0) {
            break;
        }
    }
    if (i == *numBooks) {
        printf("No more space in the library\n");
        return;
    }
    strcpy(books[i].title, title);
    strcpy(books[i].author, author);
    books[i].publicationYear = publicationYear;
    books[i].numberOfCopies = numberOfCopies;
    (*numBooks)++;
}

int main() {
    int numBooks = 0;
    struct book books[10];

    // Add books to the library
    addBook(books, &numBooks, "The Great Gatsby", "F. Scott Fitzgerald", 1925, 5);
    addBook(books, &numBooks, "To Kill a Mockingbird", "Harper Lee", 1960, 10);
    addBook(books, &numBooks, "Pride and Prejudice", "Jane Austen", 1813, 8);

    // Search for a book in the library
    int found = searchBook(books, numBooks, "To Kill a Mockingbird");
    if (found != -1) {
        printBook(&books[found]);
    } else {
        printf("Book not found\n");
    }

    return 0;
}