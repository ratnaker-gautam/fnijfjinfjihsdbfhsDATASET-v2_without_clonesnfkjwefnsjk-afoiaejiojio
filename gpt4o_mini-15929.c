//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define TITLE_LENGTH 50
#define AUTHOR_LENGTH 50

typedef struct {
    int id;
    char title[TITLE_LENGTH];
    char author[AUTHOR_LENGTH];
} Book;

typedef struct {
    char title[TITLE_LENGTH];
    int index; // Index of the book in the main array
} IndexEntry;

Book library[MAX_BOOKS];
IndexEntry indexTable[MAX_BOOKS];
int bookCount = 0;
int indexCount = 0;

void addBook(const char *title, const char *author) {
    if (bookCount < MAX_BOOKS) {
        library[bookCount].id = bookCount + 1;
        strncpy(library[bookCount].title, title, TITLE_LENGTH);
        strncpy(library[bookCount].author, author, AUTHOR_LENGTH);
        bookCount++;

        // Create index entry
        strncpy(indexTable[indexCount].title, title, TITLE_LENGTH);
        indexTable[indexCount].index = bookCount - 1;
        indexCount++;
    } else {
        printf("Library is full! Cannot add more books.\n");
    }
}

void sortIndex() {
    for (int i = 0; i < indexCount - 1; i++) {
        for (int j = 0; j < indexCount - i - 1; j++) {
            if (strcmp(indexTable[j].title, indexTable[j + 1].title) > 0) {
                IndexEntry temp = indexTable[j];
                indexTable[j] = indexTable[j + 1];
                indexTable[j + 1] = temp;
            }
        }
    }
}

void displayIndex() {
    printf("\n--- Book Index ---\n");
    for (int i = 0; i < indexCount; i++) {
        printf("%d: %s\n", i + 1, indexTable[i].title);
    }
}

int searchBookIndex(const char *title) {
    for (int i = 0; i < indexCount; i++) {
        if (strcmp(indexTable[i].title, title) == 0) {
            return indexTable[i].index;
        }
    }
    return -1; // Not found
}

void displayBook(int index) {
    if (index >= 0 && index < bookCount) {
        printf("\n--- Book Details ---\n");
        printf("ID: %d\n", library[index].id);
        printf("Title: %s\n", library[index].title);
        printf("Author: %s\n", library[index].author);
    } else {
        printf("Book not found!\n");
    }
}

int main() {
    int choice;
    char title[TITLE_LENGTH];
    char author[AUTHOR_LENGTH];

    // Adding some initial books
    addBook("The Great Gatsby", "F. Scott Fitzgerald");
    addBook("1984", "George Orwell");
    addBook("To Kill a Mockingbird", "Harper Lee");
    addBook("The Catcher in the Rye", "J.D. Salinger");
    addBook("Pride and Prejudice", "Jane Austen");

    sortIndex();

    do {
        printf("\n--- Library Database Indexing System ---\n");
        printf("1. Display Index\n");
        printf("2. Search for a Book\n");
        printf("3. Add a New Book\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Remove newline from input buffer

        switch (choice) {
            case 1:
                displayIndex();
                break;
            case 2:
                printf("Enter the title of the book: ");
                fgets(title, TITLE_LENGTH, stdin);
                title[strcspn(title, "\n")] = 0; // Remove newline
                int index = searchBookIndex(title);
                displayBook(index);
                break;
            case 3:
                printf("Enter the title of the new book: ");
                fgets(title, TITLE_LENGTH, stdin);
                title[strcspn(title, "\n")] = 0; // Remove newline

                printf("Enter the author of the new book: ");
                fgets(author, AUTHOR_LENGTH, stdin);
                author[strcspn(author, "\n")] = 0; // Remove newline

                addBook(title, author);
                sortIndex(); // Resort index after adding
                break;
            case 4:
                printf("Exiting the program. Goodbye!\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}