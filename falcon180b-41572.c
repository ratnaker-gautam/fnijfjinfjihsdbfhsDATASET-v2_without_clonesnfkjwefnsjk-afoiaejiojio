//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_BOOK_NAME 100
#define MAX_BOOK_AUTHOR 100

typedef struct {
    char name[MAX_BOOK_NAME];
    char author[MAX_BOOK_AUTHOR];
    char content[1000000]; // assuming maximum book content size is 1MB
} Book;

int num_books = 0;
Book books[MAX_BOOKS];

void add_book(char* name, char* author, char* content) {
    if (num_books >= MAX_BOOKS) {
        printf("Maximum number of books reached.\n");
        return;
    }

    strcpy(books[num_books].name, name);
    strcpy(books[num_books].author, author);
    strcpy(books[num_books].content, content);

    num_books++;
}

void display_books() {
    printf("Number of books: %d\n", num_books);
    for (int i = 0; i < num_books; i++) {
        printf("Book %d:\nName: %s\nAuthor: %s\n", i+1, books[i].name, books[i].author);
    }
}

void search_book(char* search_term) {
    int found = 0;
    for (int i = 0; i < num_books; i++) {
        if (strstr(books[i].name, search_term) || strstr(books[i].author, search_term)) {
            printf("Book found: %s by %s\n", books[i].name, books[i].author);
            found = 1;
        }
    }

    if (!found) {
        printf("No book found.\n");
    }
}

int main() {
    add_book("The Great Gatsby", "F. Scott Fitzgerald", "In my younger and more vulnerable years my father gave me some advice that I've been turning over in my mind ever since. 'Whenever you feel like criticizing any one,' he told me, 'just remember that all the people in this world haven't had the advantages that you've had.'");
    add_book("To Kill a Mockingbird", "Harper Lee", "When he was nearly thirteen, my brother Jem got his arm badly broken at the elbow.");

    display_books();

    search_book("Gatsby");

    return 0;
}