//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define MAX_BOOKS 50

typedef struct {
    char title[100];
    char author[100];
    char content[10000];
} Book;

Book library[MAX_BOOKS];
int bookCount = 0;

void addBook();
void displayBooks();
void readBook();
void clearInputBuffer();

int main() {
    int choice;

    while (1) {
        printf("\n=== Cryptic E-Book Reader ===\n");
        printf("1. Add a new book\n");
        printf("2. Display all books\n");
        printf("3. Read a book\n");
        printf("4. Exit\n");
        printf("Choose an operation: ");
        scanf("%d", &choice);
        clearInputBuffer();

        switch (choice) {
            case 1:
                addBook();
                break;
            case 2:
                displayBooks();
                break;
            case 3:
                readBook();
                break;
            case 4:
                printf("Shutting the system...\n");
                return 0;
            default:
                printf("Invalid choice, try again.\n");
        }
    }
    return 0;
}

void addBook() {
    if (bookCount >= MAX_BOOKS) {
        printf("Library is full, cannot add more books.\n");
        return;
    }

    printf("Enter book title: ");
    fgets(library[bookCount].title, sizeof(library[bookCount].title), stdin);
    strtok(library[bookCount].title, "\n");

    printf("Enter author name: ");
    fgets(library[bookCount].author, sizeof(library[bookCount].author), stdin);
    strtok(library[bookCount].author, "\n");

    printf("Enter book content (end with a blank line):\n");
    char line[BUFFER_SIZE];
    library[bookCount].content[0] = '\0'; // Initialize content

    while (1) {
        fgets(line, sizeof(line), stdin);
        if (strcmp(line, "\n") == 0)
            break;
        strcat(library[bookCount].content, line);
    }

    bookCount++;
    printf("Book added to library.\n");
}

void displayBooks() {
    if (bookCount == 0) {
        printf("No books available in the library.\n");
        return;
    }

    printf("\nAvailable Books:\n");
    for (int i = 0; i < bookCount; i++) {
        printf("%d. %s by %s\n", i + 1, library[i].title, library[i].author);
    }
}

void readBook() {
    displayBooks();

    int choice;
    printf("Enter the number of the book to read: ");
    scanf("%d", &choice);
    clearInputBuffer();

    if (choice < 1 || choice > bookCount) {
        printf("Invalid choice, returning to the main menu.\n");
        return;
    }

    printf("\nReading '%s' by %s:\n", library[choice - 1].title, library[choice - 1].author);
    printf("%s\n", library[choice - 1].content);
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}