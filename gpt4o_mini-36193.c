//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 10
#define MAX_TITLE_LENGTH 100
#define MAX_CONTENT_LENGTH 1000

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char content[MAX_CONTENT_LENGTH];
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int count;
} Library;

// Function Declarations
void initializeLibrary(Library *lib);
void addBook(Library *lib, const char *title, const char *content);
void displayBooks(const Library *lib);
void readBook(const Library *lib, int index);
void displayTitleIntroduction(const char *title);
void clearScreen();

int main() {
    Library library;
    initializeLibrary(&library);

    addBook(&library, "Romeo and Juliet: A Tragedy", 
        "In fair Verona, where we lay our scene, \n"
        "From ancient grudge break to new mutiny, \n"
        "Where civil blood makes civil hands unclean. \n"
        "From forth the fatal loins of these two foes \n"
        "A pair of star-crossed lovers take their life; \n");

    addBook(&library, "The Death of Romeo", 
        "Romeo leaps to the brink of the Verona tomb, \n"
        "With poison vial clutched close to his heart, \n"
        "He drinks to unite his soul with Juliet's. \n");

    addBook(&library, "The Lament of Juliet", 
        "My love is gone! My heart is buried deep, \n"
        "In shadows of despair, where darkness creeps. \n"
        "To end our fate, by death’s cold embrace, \n"
        "Together forever, in this sacred place. \n");

    int choice;
    do {
        clearScreen();
        printf("Welcome to the Library of Love and Tragedy!\n");
        printf("1. Display Books\n");
        printf("2. Read a Book\n");
        printf("3. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayBooks(&library);
                break;
            case 2:
                {
                    int bookIndex;
                    printf("Enter the index of the book you wish to read (0 to %d): ", library.count - 1);
                    scanf("%d", &bookIndex);
                    if (bookIndex >= 0 && bookIndex < library.count) {
                        readBook(&library, bookIndex);
                    } else {
                        printf("Invalid index. Please try again.\n");
                    }
                }
                break;
            case 3:
                printf("Farewell, dear reader. Until we meet again.\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
                break;
        }

        // Pause for user input
        printf("\nPress Enter to continue...\n");
        getchar(); // clear newline
        getchar(); // wait for user input
    } while (choice != 3);

    return 0;
}

void initializeLibrary(Library *lib) {
    lib->count = 0;
}

void addBook(Library *lib, const char *title, const char *content) {
    if (lib->count < MAX_BOOKS) {
        strncpy(lib->books[lib->count].title, title, MAX_TITLE_LENGTH);
        strncpy(lib->books[lib->count].content, content, MAX_CONTENT_LENGTH);
        lib->count++;
    } else {
        printf("Library is full, cannot add more books.\n");
    }
}

void displayBooks(const Library *lib) {
    printf("Books Available in the Library:\n");
    for (int i = 0; i < lib->count; i++) {
        printf("%d: %s\n", i, lib->books[i].title);
    }
}

void readBook(const Library *lib, int index) {
    printf("\nReading '%s':\n", lib->books[index].title);
    // Show title introduction in a theatrical tone
    displayTitleIntroduction(lib->books[index].title);
    printf("%s\n", lib->books[index].content);
}

void displayTitleIntroduction(const char *title) {
    printf("----------------------------\n");
    printf("In glorious prose, we present:\n");
    printf("'%s'\n", title);
    printf("----------------------------\n");
}

void clearScreen() {
    // Clears the console, using ANSI escape codes
    printf("\033[H\033[J"); 
}