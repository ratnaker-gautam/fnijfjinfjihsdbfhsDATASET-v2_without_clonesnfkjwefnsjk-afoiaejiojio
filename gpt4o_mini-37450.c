//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_TITLE_LENGTH 100
#define MAX_CONTENT_LENGTH 2048
#define MAX_BOOKS 50

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char content[MAX_CONTENT_LENGTH];
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int count;
} Library;

void initLibrary(Library *library) {
    library->count = 0;
}

void addBook(Library *library, const char *title, const char *content) {
    if (library->count >= MAX_BOOKS) {
        printf("Library is full! Can't add more books.\n");
        return;
    }
    strncpy(library->books[library->count].title, title, MAX_TITLE_LENGTH);
    strncpy(library->books[library->count].content, content, MAX_CONTENT_LENGTH);
    library->count++;
}

void listBooks(Library *library) {
    printf("\n--- Available Books ---\n");
    for (int i = 0; i < library->count; i++) {
        printf("%d. %s\n", i + 1, library->books[i].title);
    }
    printf("-----------------------\n");
}

void readBook(Library *library, int index) {
    if (index < 0 || index >= library->count) {
        printf("Invalid book selection!\n");
        return;
    }

    printf("\n--- Reading %s ---\n", library->books[index].title);
    printf("%s\n", library->books[index].content);
}

int main() {
    Library library;
    initLibrary(&library);

    // Sample books for the futuristic library
    addBook(&library, "Quantum Minds", "Enter a world where thoughts can travel through time and reality blurs with imagination.");
    addBook(&library, "Galactic Trains", "Hop on board as you ride the intergalactic railways spanning galaxies and dimensions.");
    addBook(&library, "AI Hearts", "A thrilling love story between a human and an advanced AI who learns what it means to love.");
    addBook(&library, "The Last City", "Explore the remnants of humanity in a city that transcends time and space.");

    while (1) {
        printf("\nFuturistic Ebook Reader\n");
        printf("=======================\n");
        listBooks(&library);
        
        printf("Enter the number of the book to read (or 0 to exit): ");
        int choice;
        scanf("%d", &choice);

        if (choice == 0) {
            printf("Exiting the Ebook Reader. Until next time!\n");
            break;
        }
        readBook(&library, choice - 1);
    }
    
    return 0;
}