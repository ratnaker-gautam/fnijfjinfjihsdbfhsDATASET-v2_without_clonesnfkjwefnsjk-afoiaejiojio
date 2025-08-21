//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LENGTH 100
#define MAX_CONTENT_LENGTH 1000
#define MAX_SEARCH_LENGTH 30

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char content[MAX_CONTENT_LENGTH];
} Book;

void displayWelcomeScreen() {
    printf("======================================\n");
    printf("        Futuristic eBook Reader       \n");
    printf("======================================\n");
    printf("Welcome to the eBook Reading Experience\n");
    printf("Navigate your library of digital realms\n");
}

void displayBooks(Book books[], int count) {
    printf("\nAvailable eBooks:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s\n", i + 1, books[i].title);
    }
}

void readBook(Book book) {
    printf("\nReading: %s\n", book.title);
    printf("======================================\n");
    printf("%s\n", book.content);
    printf("======================================\n");
}

void searchInBook(Book book, const char* keyword) {
    if (strstr(book.content, keyword) != NULL) {
        printf("Keyword '%s' found in book: '%s'\n", keyword, book.title);
    } else {
        printf("Keyword '%s' not found in book: '%s'\n", keyword, book.title);
    }
}

int main() {
    Book library[MAX_BOOKS];
    int bookCount = 0;

    // Adding example books to the library
    strcpy(library[bookCount].title, "The Quantum Enigma");
    strcpy(library[bookCount].content, 
           "In a world where quantum mechanics reigns supreme,\n"
           "the boundaries of reality blur and bend...\n");
    bookCount++;

    strcpy(library[bookCount].title, "Artificial Consciousness");
    strcpy(library[bookCount].content, 
           "As machines evolve, the question arises: what defines consciousness?\n"
           "This book explores the philosophical implications...\n");
    bookCount++;

    strcpy(library[bookCount].title, "The Ascendancy of AI");
    strcpy(library[bookCount].content, 
           "The rise of AI has transformed society, reshaping economies and cultures...\n"
           "Can humanity coexist with its creations?\n");
    bookCount++;

    displayWelcomeScreen();

    int choice;
    do {
        displayBooks(library, bookCount);
        printf("\nEnter the number of the book to read, or 0 to exit: ");
        scanf("%d", &choice);

        if (choice > 0 && choice <= bookCount) {
            readBook(library[choice - 1]);
            
            char searchKeyword[MAX_SEARCH_LENGTH];
            printf("\nEnter a keyword to search in this book (or type 'exit' to continue): ");
            scanf("%s", searchKeyword);
            
            while (strcmp(searchKeyword, "exit") != 0) {
                searchInBook(library[choice - 1], searchKeyword);
                printf("\nEnter another keyword to search (or type 'exit' to continue): ");
                scanf("%s", searchKeyword);
            }
        }
    } while (choice != 0);

    printf("Thank you for using the Futuristic eBook Reader! Safe travels through your digital realms.\n");
    return 0;
}