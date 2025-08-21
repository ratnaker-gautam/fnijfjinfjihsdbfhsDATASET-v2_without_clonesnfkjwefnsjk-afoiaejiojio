//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_MEMBERS 50

typedef struct Book {
    char title[50];
    char author[50];
    int quantity;
} Book;

typedef struct Member {
    char name[50];
    char address[100];
    int membership_id;
} Member;

Book books[MAX_BOOKS];
Member members[MAX_MEMBERS];

void addBook(Book book) {
    int i = 0;
    for (i = 0; i < MAX_BOOKS; i++) {
        if (books[i].quantity == 0) {
            strcpy(books[i].title, book.title);
            strcpy(books[i].author, book.author);
            books[i].quantity = book.quantity;
            return;
        }
    }
    printf("Error: No space for book.\n");
}

void addMember(Member member) {
    int i = 0;
    for (i = 0; i < MAX_MEMBERS; i++) {
        if (members[i].membership_id == 0) {
            strcpy(members[i].name, member.name);
            strcpy(members[i].address, member.address);
            members[i].membership_id = member.membership_id;
            return;
        }
    }
    printf("Error: No space for member.\n");
}

void searchBook(char *title) {
    int i = 0;
    for (i = 0; i < MAX_BOOKS; i++) {
        if (strcmp(books[i].title, title) == 0) {
            printf("Title: %s\n", books[i].title);
            printf("Author: %s\n", books[i].author);
            printf("Quantity: %d\n", books[i].quantity);
            return;
        }
    }
    printf("Book not found.\n");
}

void searchMember(int membership_id) {
    int i = 0;
    for (i = 0; i < MAX_MEMBERS; i++) {
        if (members[i].membership_id == membership_id) {
            printf("Name: %s\n", members[i].name);
            printf("Address: %s\n", members[i].address);
            return;
        }
    }
    printf("Member not found.\n");
}

int main() {
    Book book1 = {"The Lord of the Flies", "William Golding", 5};
    addBook(book1);

    Member member1 = {"John Doe", "123 Main St.", 1};
    addMember(member1);

    searchBook("The Lord of the Flies");
    searchMember(1);

    return 0;
}