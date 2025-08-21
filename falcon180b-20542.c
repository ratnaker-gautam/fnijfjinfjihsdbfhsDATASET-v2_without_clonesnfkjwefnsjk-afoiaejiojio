//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 50
#define MAX_CHARS 1000000

typedef struct {
    char title[50];
    char author[50];
    char content[MAX_CHARS];
} Book;

void addBook(Book* books, int numBooks, char* title, char* author, char* content) {
    if (numBooks >= MAX_BOOKS) {
        printf("Error: Maximum number of books reached.\n");
        return;
    }

    strcpy(books[numBooks].title, title);
    strcpy(books[numBooks].author, author);
    strcpy(books[numBooks].content, content);

    numBooks++;
}

void displayBooks(Book* books, int numBooks) {
    printf("List of Books:\n");
    for (int i = 0; i < numBooks; i++) {
        printf("%d. %s by %s\n", i+1, books[i].title, books[i].author);
    }
}

void readBook(Book* books, int numBooks, int bookIndex) {
    if (bookIndex >= numBooks || bookIndex < 1) {
        printf("Error: Invalid book index.\n");
        return;
    }

    printf("\n%s by %s:\n\n", books[bookIndex-1].title, books[bookIndex-1].author);
    printf("%s", books[bookIndex-1].content);
}

int main() {
    Book books[MAX_BOOKS];
    int numBooks = 0;

    addBook(books, numBooks, "The Great Gatsby", "F. Scott Fitzgerald", "In my younger and more vulnerable years my father gave me some advice that I've been turning over in my mind ever since. 'Whenever you feel like criticizing anyone,' he told me, 'just remember that all the people in this world haven't had the advantages that you've had.'");
    addBook(books, numBooks, "To Kill a Mockingbird", "Harper Lee", "When he was nearly thirteen, my brother Jem got his arm badly broken at the elbow.");

    displayBooks(books, numBooks);

    int bookIndex;
    printf("\nEnter the index of the book you want to read: ");
    scanf("%d", &bookIndex);

    readBook(books, numBooks, bookIndex);

    return 0;
}