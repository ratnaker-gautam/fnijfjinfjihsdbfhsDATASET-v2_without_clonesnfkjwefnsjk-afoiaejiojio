//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define TITLE_LENGTH 50

typedef struct {
    char title[TITLE_LENGTH];
    char author[TITLE_LENGTH];
    int year;
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int count;
} Library;

// Function prototypes
void initializeLibrary(Library *library);
void addBook(Library *library);
void searchBook(Library *library);
void displayBooks(Library *library);
void clearInputBuffer();

int main() {
    Library library;
    initializeLibrary(&library);
    
    int choice;
    
    do {
        printf("\n😊 Welcome to the Happy Library Indexing System! 😊\n");
        printf("1. Add a Book\n");
        printf("2. Search for a Book\n");
        printf("3. Display All Books\n");
        printf("4. Exit\n");
        printf("Please enter your choice: ");
        scanf("%d", &choice);
        clearInputBuffer();
        
        switch (choice) {
            case 1:
                addBook(&library);
                break;
            case 2:
                searchBook(&library);
                break;
            case 3:
                displayBooks(&library);
                break;
            case 4:
                printf("Thank you for using our Happy Library! Goodbye! 🎉\n");
                break;
            default:
                printf("😅 Invalid choice! Please try again.\n");
        }
    } while (choice != 4);
    
    return 0;
}

void initializeLibrary(Library *library) {
    library->count = 0;
    printf("The library has been initialized! Ready to add some happiness! 🌟\n");
}

void addBook(Library *library) {
    if (library->count < MAX_BOOKS) {
        Book *book = &library->books[library->count];
        printf("📚 Enter the title of the book: ");
        fgets(book->title, TITLE_LENGTH, stdin);
        strtok(book->title, "\n");  // Remove trailing newline

        printf("✍️ Enter the author's name: ");
        fgets(book->author, TITLE_LENGTH, stdin);
        strtok(book->author, "\n");  // Remove trailing newline

        printf("📅 Enter the year of publication: ");
        scanf("%d", &book->year);
        clearInputBuffer();
        
        library->count++;
        printf("🎉 Book added successfully! Your library now has %d books.\n", library->count);
    } else {
        printf("😢 The library is full! Can't add more books right now.\n");
    }
}

void searchBook(Library *library) {
    char searchTitle[TITLE_LENGTH];
    printf("🔍 Enter the title of the book you want to search: ");
    fgets(searchTitle, TITLE_LENGTH, stdin);
    strtok(searchTitle, "\n");  // Remove trailing newline
    
    for (int i = 0; i < library->count; i++) {
        if (strcasecmp(library->books[i].title, searchTitle) == 0) {
            printf("🎊 Book found! Title: '%s', Author: '%s', Year: %d\n", 
                   library->books[i].title, library->books[i].author, library->books[i].year);
            return;
        }
    }
    
    printf("😞 The book titled '%s' was not found in the library.\n", searchTitle);
}

void displayBooks(Library *library) {
    if (library->count == 0) {
        printf("📖 The library is empty! Let's add some books!\n");
    } else {
        printf("📚 Here are all the books in the library:\n");
        for (int i = 0; i < library->count; i++) {
            printf("%d. Title: '%s', Author: '%s', Year: %d\n", 
                   i + 1, library->books[i].title, library->books[i].author, library->books[i].year);
        }
    }
}

void clearInputBuffer() {
    while (getchar() != '\n'); // Clear the input buffer
}