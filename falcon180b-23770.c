//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char title[MAX_WORD_LENGTH];
    char author[MAX_WORD_LENGTH];
    char content[MAX_WORDS][MAX_WORD_LENGTH];
    int num_words;
} Book;

void add_book(Book *books, int num_books, char *title, char *author, char *content, int num_words) {
    strcpy(books[num_books].title, title);
    strcpy(books[num_books].author, author);
    strcpy(books[num_books].content[0], content);
    books[num_books].num_words = num_words;
}

void print_book(Book *books, int num_books, int book_index) {
    printf("Title: %s\n", books[book_index].title);
    printf("Author: %s\n", books[book_index].author);
    printf("Content:\n");
    for (int i = 0; i < books[book_index].num_words; i++) {
        printf("%s ", books[book_index].content[i]);
    }
    printf("\n");
}

int main() {
    Book books[MAX_BOOKS];
    int num_books = 0;

    add_book(books, num_books, "The Catcher in the Rye", "J.D. Salinger", "If you really want to hear about it, the first thing you'll probably want to know is where I was born, and what my lousy childhood was like, and how my parents were occupied and all before they had me, and all that David Copperfield kind of crap, but I don't feel like going into it, if you want to know the truth.", 50);
    num_books++;

    add_book(books, num_books, "To Kill a Mockingbird", "Harper Lee", "When he was nearly thirteen, my brother Jem got his arm badly broken at the elbow.", 20);
    num_books++;

    int choice;
    while (1) {
        printf("1. Print book\n2. Exit\n");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("Enter book index (0 to %d): ", num_books - 1);
            int book_index;
            scanf("%d", &book_index);
            print_book(books, num_books, book_index);
        } else if (choice == 2) {
            break;
        } else {
            printf("Invalid choice.\n");
        }
    }

    return 0;
}