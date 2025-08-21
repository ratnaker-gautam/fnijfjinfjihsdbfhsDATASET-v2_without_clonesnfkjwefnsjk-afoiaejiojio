//Code Llama-13B DATASET v1.0 Category: Database querying ; Style: invasive
// C Database querying example program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structures
struct Person {
    char name[50];
    int age;
};

struct Book {
    char title[50];
    char author[50];
    int pages;
};

// Function prototypes
void insert_person(struct Person*);
void insert_book(struct Book*);
void search_person(struct Person*);
void search_book(struct Book*);

// Main function
int main() {
    struct Person p1 = {"John", 30};
    struct Book b1 = {"Harry Potter", "J.K. Rowling", 300};

    insert_person(&p1);
    insert_book(&b1);

    search_person(&p1);
    search_book(&b1);

    return 0;
}

// Insert person function
void insert_person(struct Person* p) {
    printf("Inserting person %s with age %d\n", p->name, p->age);
}

// Insert book function
void insert_book(struct Book* b) {
    printf("Inserting book %s by %s with %d pages\n", b->title, b->author, b->pages);
}

// Search person function
void search_person(struct Person* p) {
    printf("Searching for person %s with age %d\n", p->name, p->age);
}

// Search book function
void search_book(struct Book* b) {
    printf("Searching for book %s by %s with %d pages\n", b->title, b->author, b->pages);
}