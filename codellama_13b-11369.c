//Code Llama-13B DATASET v1.0 Category: Database simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 100
#define MAX_BOOKS 1000

struct User {
    char name[256];
    int age;
    char address[256];
};

struct Book {
    char title[256];
    char author[256];
    int pages;
    char genre[256];
};

struct Database {
    struct User users[MAX_USERS];
    struct Book books[MAX_BOOKS];
    int num_users;
    int num_books;
};

void print_users(struct Database *db) {
    for (int i = 0; i < db->num_users; i++) {
        printf("%s (%d) - %s\n", db->users[i].name, db->users[i].age, db->users[i].address);
    }
}

void print_books(struct Database *db) {
    for (int i = 0; i < db->num_books; i++) {
        printf("%s by %s (%d pages) - %s\n", db->books[i].title, db->books[i].author, db->books[i].pages, db->books[i].genre);
    }
}

int main() {
    struct Database db;
    db.num_users = 0;
    db.num_books = 0;

    // Add some users
    struct User user1;
    strcpy(user1.name, "John Doe");
    user1.age = 30;
    strcpy(user1.address, "123 Main St");
    db.users[db.num_users++] = user1;

    struct User user2;
    strcpy(user2.name, "Jane Doe");
    user2.age = 25;
    strcpy(user2.address, "456 Elm St");
    db.users[db.num_users++] = user2;

    // Add some books
    struct Book book1;
    strcpy(book1.title, "The Great Gatsby");
    strcpy(book1.author, "F. Scott Fitzgerald");
    book1.pages = 200;
    strcpy(book1.genre, "Classic Fiction");
    db.books[db.num_books++] = book1;

    struct Book book2;
    strcpy(book2.title, "To Kill a Mockingbird");
    strcpy(book2.author, "Harper Lee");
    book2.pages = 300;
    strcpy(book2.genre, "Classic Fiction");
    db.books[db.num_books++] = book2;

    // Print the users and books
    print_users(&db);
    print_books(&db);

    return 0;
}