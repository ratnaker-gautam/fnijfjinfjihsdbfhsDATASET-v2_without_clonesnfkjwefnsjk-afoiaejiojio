//GPT-4o-mini DATASET v1.0 Category: Music Library Management System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_BOOKS 100
#define TITLE_LEN 50
#define AUTHOR_LEN 50

typedef struct {
    char title[TITLE_LEN];
    char author[AUTHOR_LEN];
    int id;
    int available; // 1 if available, 0 if checked out
} Book;

Book library[MAX_BOOKS];
int totalBooks = 0;

sem_t semaphore;

void addBook(const char *title, const char *author) {
    sem_wait(&semaphore);
    if (totalBooks < MAX_BOOKS) {
        strcpy(library[totalBooks].title, title);
        strcpy(library[totalBooks].author, author);
        library[totalBooks].id = totalBooks + 1;
        library[totalBooks].available = 1; // Available by default
        totalBooks++;
        printf("Book added: %s by %s (ID: %d)\n", title, author, totalBooks);
    } else {
        printf("Library is full! Cannot add more books.\n");
    }
    sem_post(&semaphore);
}

void checkOutBook(int id) {
    sem_wait(&semaphore);
    if (id > 0 && id <= totalBooks) {
        if (library[id - 1].available) {
            library[id - 1].available = 0;
            printf("Book checked out: %s by %s (ID: %d)\n",
                library[id - 1].title, library[id - 1].author, id);
        } else {
            printf("Book ID %d is already checked out.\n", id);
        }
    } else {
        printf("Invalid book ID: %d\n", id);
    }
    sem_post(&semaphore);
}

void returnBook(int id) {
    sem_wait(&semaphore);
    if (id > 0 && id <= totalBooks) {
        if (!library[id - 1].available) {
            library[id - 1].available = 1;
            printf("Book returned: %s by %s (ID: %d)\n",
                library[id - 1].title, library[id - 1].author, id);
        } else {
            printf("Book ID %d was not checked out.\n", id);
        }
    } else {
        printf("Invalid book ID: %d\n", id);
    }
    sem_post(&semaphore);
}

void listBooks() {
    sem_wait(&semaphore);
    printf("\nList of Books:\n");
    for (int i = 0; i < totalBooks; i++) {
        printf("ID: %d, Title: %s, Author: %s, %s\n",
               library[i].id,
               library[i].title,
               library[i].author,
               library[i].available ? "Available" : "Checked Out");
    }
    sem_post(&semaphore);
}

void *addBooksThread(void *arg) {
    addBook("1984", "George Orwell");
    addBook("To Kill a Mockingbird", "Harper Lee");
    addBook("The Great Gatsby", "F. Scott Fitzgerald");
    return NULL;
}

void *checkoutBooksThread(void *arg) {
    checkOutBook(1);
    checkOutBook(2);
    checkOutBook(10); // Invalid ID for testing
    return NULL;
}

void *returnBooksThread(void *arg) {
    returnBook(1);
    returnBook(10); // Invalid ID for testing
    returnBook(2);
    returnBook(2); // Trying to return an already returned book
    return NULL;
}

int main() {
    pthread_t addThread, checkoutThread, returnThread;

    // Initialize semaphore
    sem_init(&semaphore, 0, 1);

    pthread_create(&addThread, NULL, addBooksThread, NULL);
    pthread_join(addThread, NULL); // Wait for add books to finish

    listBooks(); // List all books after adding

    pthread_create(&checkoutThread, NULL, checkoutBooksThread, NULL);
    pthread_join(checkoutThread, NULL); // Wait for checkout to finish

    listBooks(); // List all books after checkout

    pthread_create(&returnThread, NULL, returnBooksThread, NULL);
    pthread_join(returnThread, NULL); // Wait for return to finish

    listBooks(); // Final list of books

    // Destroy semaphore
    sem_destroy(&semaphore);

    return 0;
}