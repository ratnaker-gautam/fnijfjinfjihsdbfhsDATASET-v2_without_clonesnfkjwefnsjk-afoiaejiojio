//GPT-4o-mini DATASET v1.0 Category: Data structures visualization ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_MEMBERS 50
#define MAX_TITLE_LEN 100
#define MAX_NAME_LEN 50

typedef struct {
    int id;
    char title[MAX_TITLE_LEN];
    int isBorrowed; // 1 if borrowed, 0 if available
} Book;

typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    int borrowedBookId; // -1 if no book is borrowed
} Member;

typedef struct {
    Book books[MAX_BOOKS];
    Member members[MAX_MEMBERS];
    int bookCount;
    int memberCount;
} Library;

// Function to initialize the library
void initializeLibrary(Library *lib) {
    lib->bookCount = 0;
    lib->memberCount = 0;
}

// Function to add a book
void addBook(Library *lib, const char *title) {
    if (lib->bookCount < MAX_BOOKS) {
        Book *newBook = &lib->books[lib->bookCount++];
        newBook->id = lib->bookCount; // Book ID starts from 1
        strncpy(newBook->title, title, MAX_TITLE_LEN);
        newBook->isBorrowed = 0; // Not borrowed
        printf("Added book: %s (ID: %d)\n", newBook->title, newBook->id);
    } else {
        printf("Library is full! Cannot add more books.\n");
    }
}

// Function to add a member
void addMember(Library *lib, const char *name) {
    if (lib->memberCount < MAX_MEMBERS) {
        Member *newMember = &lib->members[lib->memberCount++];
        newMember->id = lib->memberCount; // Member ID starts from 1
        strncpy(newMember->name, name, MAX_NAME_LEN);
        newMember->borrowedBookId = -1; // No book borrowed
        printf("Added member: %s (ID: %d)\n", newMember->name, newMember->id);
    } else {
        printf("Member list is full! Cannot add more members.\n");
    }
}

// Function for a member to borrow a book
void borrowBook(Library *lib, int memberId, int bookId) {
    if (memberId > 0 && memberId <= lib->memberCount && bookId > 0 && bookId <= lib->bookCount) {
        Member *member = &lib->members[memberId - 1];
        Book *book = &lib->books[bookId - 1];

        if (!book->isBorrowed && member->borrowedBookId == -1) {
            book->isBorrowed = 1;
            member->borrowedBookId = book->id;
            printf("%s borrowed '%s'.\n", member->name, book->title);
        } else {
            printf("Cannot borrow book. It may be already borrowed or member has a book.\n");
        }
    } else {
        printf("Invalid member ID or book ID.\n");
    }
}

// Function for a member to return a book
void returnBook(Library *lib, int memberId) {
    if (memberId > 0 && memberId <= lib->memberCount) {
        Member *member = &lib->members[memberId - 1];
        
        if (member->borrowedBookId != -1) {
            int bookId = member->borrowedBookId;
            Book *book = &lib->books[bookId - 1];
            book->isBorrowed = 0;
            printf("%s returned '%s'.\n", member->name, book->title);
            member->borrowedBookId = -1;
        } else {
            printf("%s has no book to return.\n", member->name);
        }
    } else {
        printf("Invalid member ID.\n");
    }
}

// Function to display the library's inventory
void displayInventory(Library *lib) {
    printf("\nLibrary Inventory:\n");
    for (int i = 0; i < lib->bookCount; i++) {
        Book *book = &lib->books[i];
        printf("Book ID: %d, Title: '%s', Status: %s\n", 
               book->id, book->title, book->isBorrowed ? "Borrowed" : "Available");
    }
}

// Function to display the members
void displayMembers(Library *lib) {
    printf("\nLibrary Members:\n");
    for (int i = 0; i < lib->memberCount; i++) {
        Member *member = &lib->members[i];
        printf("Member ID: %d, Name: '%s', Borrowed Book ID: %d\n", 
               member->id, member->name, member->borrowedBookId);
    }
}

int main() {
    Library lib;
    initializeLibrary(&lib);

    addBook(&lib, "The Catcher in the Rye");
    addBook(&lib, "To Kill a Mockingbird");
    addBook(&lib, "1984");
    addMember(&lib, "Alice Smith");
    addMember(&lib, "Bob Johnson");

    displayInventory(&lib);
    displayMembers(&lib);

    borrowBook(&lib, 1, 2); // Alice borrows book with ID 2
    borrowBook(&lib, 2, 2); // Bob tries to borrow the same book
    displayInventory(&lib);
    displayMembers(&lib);

    returnBook(&lib, 1); // Alice returns her book
    displayInventory(&lib);

    return 0;
}