//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LENGTH 100
#define MAX_CONTENT_LENGTH 5000

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char content[MAX_CONTENT_LENGTH];
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int count;
} Library;

void initializeLibrary(Library *library) {
    library->count = 0;
    printf("📚 Your E-book Library is ready! 🎉\n");
}

void addBook(Library *library) {
    if (library->count >= MAX_BOOKS) {
        printf("😟 Oops! You've reached the maximum number of books in your library.\n");
        return;
    }

    Book newBook;
    printf("✏️ Enter title of the book: ");
    fgets(newBook.title, sizeof(newBook.title), stdin);
    newBook.title[strcspn(newBook.title, "\n")] = 0; // Remove newline

    printf("📖 Enter content of the book: \n");
    fgets(newBook.content, sizeof(newBook.content), stdin);
    newBook.content[strcspn(newBook.content, "\n")] = 0; // Remove newline

    library->books[library->count] = newBook;
    library->count++;
    printf("🎊 Book '%s' added successfully to your library! 📚\n", newBook.title);
}

void listBooks(Library *library) {
    if (library->count == 0) {
        printf("😔 Your library is empty! Add some books to start reading! 📖\n");
        return;
    }

    printf("🌟 Your Library contains the following books:\n");
    for (int i = 0; i < library->count; i++) {
        printf("%d. %s\n", i + 1, library->books[i].title);
    }
}

void readBook(Library *library) {
    listBooks(library);
    
    if (library->count == 0) return;

    int choice;
    printf("🤔 Which book would you like to read? Enter the number: ");
    scanf("%d", &choice);
    getchar();  // Clearing buffer

    if (choice < 1 || choice > library->count) {
        printf("🚫 Sorry! That's not a valid selection. Please choose a number from above.\n");
        return;
    }

    printf("🎊 You are now reading '%s':\n", library->books[choice - 1].title);
    printf("%s\n", library->books[choice - 1].content);
}

void menu() {
    printf("🌈 Welcome to Your E-book Reader! 🥳\n");
    printf("1. Add a new book 📚\n");
    printf("2. List all books 📜\n");
    printf("3. Read a book 🔍\n");
    printf("4. Exit ❌\n");
}

int main() {
    Library library;
    initializeLibrary(&library);

    int selection;

    while (1) {
        menu();
        printf("✅ Please select an option: ");
        scanf("%d", &selection);
        getchar();  // Clearing buffer

        switch (selection) {
            case 1:
                addBook(&library);
                break;

            case 2:
                listBooks(&library);
                break;

            case 3:
                readBook(&library);
                break;

            case 4:
                printf("👋 Thank you for using the E-book Reader! Goodbye! 🌈\n");
                return 0;

            default:
                printf("🚫 Invalid choice. Please select a valid option.\n");
        }
    }

    return 0;
}