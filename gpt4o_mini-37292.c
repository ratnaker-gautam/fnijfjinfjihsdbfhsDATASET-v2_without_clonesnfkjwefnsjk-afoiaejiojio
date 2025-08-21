//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define TITLE_LENGTH 100
#define AUTHOR_LENGTH 100

typedef struct {
    char title[TITLE_LENGTH];
    char author[AUTHOR_LENGTH];
    int publication_year;
} Book;

void addBook(Book *library, int *count);
void listBooks(Book *library, int count);
void searchBook(Book *library, int count);
void saveLibraryToFile(Book *library, int count);
void loadLibraryFromFile(Book *library, int *count);

int main() {
    Book library[MAX_BOOKS];
    int bookCount = 0;
    int choice;

    loadLibraryFromFile(library, &bookCount);

    do {
        printf("\n=== Library Management System ===\n");
        printf("1. Add a Book\n");
        printf("2. List All Books\n");
        printf("3. Search for a Book\n");
        printf("4. Save Library to File\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // Clear newline character from input buffer

        switch (choice) {
            case 1:
                addBook(library, &bookCount);
                break;
            case 2:
                listBooks(library, bookCount);
                break;
            case 3:
                searchBook(library, bookCount);
                break;
            case 4:
                saveLibraryToFile(library, bookCount);
                break;
            case 5:
                printf("Exiting the program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please choose again.\n");
        }
    } while (choice != 5);

    return 0;
}

void addBook(Book *library, int *count) {
    if (*count >= MAX_BOOKS) {
        printf("Library is full! Cannot add more books.\n");
        return;
    }

    printf("Enter book title: ");
    fgets(library[*count].title, TITLE_LENGTH, stdin);
    library[*count].title[strcspn(library[*count].title, "\n")] = '\0'; // Remove newline

    printf("Enter author name: ");
    fgets(library[*count].author, AUTHOR_LENGTH, stdin);
    library[*count].author[strcspn(library[*count].author, "\n")] = '\0'; // Remove newline

    printf("Enter publication year: ");
    scanf("%d", &library[*count].publication_year);
    getchar(); // Clear newline character from input buffer

    (*count)++;
    printf("Book added successfully!\n");
}

void listBooks(Book *library, int count) {
    if (count == 0) {
        printf("No books in the library.\n");
        return;
    }

    printf("\n=== List of Books ===\n");
    for (int i = 0; i < count; i++) {
        printf("Book %d: %s by %s (%d)\n", i + 1, library[i].title, library[i].author, library[i].publication_year);
    }
}

void searchBook(Book *library, int count) {
    char query[TITLE_LENGTH];
    printf("Enter the title or author to search: ");
    fgets(query, TITLE_LENGTH, stdin);
    query[strcspn(query, "\n")] = '\0'; // Remove newline

    printf("\n=== Search Results ===\n");
    int found = 0;
    for (int i = 0; i < count; i++) {
        if (strstr(library[i].title, query) != NULL || strstr(library[i].author, query) != NULL) {
            printf("Found: %s by %s (%d)\n", library[i].title, library[i].author, library[i].publication_year);
            found++;
        }
    }
    if (found == 0) {
        printf("No matches found.\n");
    }
}

void saveLibraryToFile(Book *library, int count) {
    FILE *file = fopen("library.txt", "w");
    if (file == NULL) {
        printf("Error saving library! Please try again.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%s,%d\n", library[i].title, library[i].author, library[i].publication_year);
    }

    fclose(file);
    printf("Library saved to file successfully!\n");
}

void loadLibraryFromFile(Book *library, int *count) {
    FILE *file = fopen("library.txt", "r");
    if (file == NULL) {
        printf("No saved library found, starting fresh.\n");
        return;
    }

    while (fscanf(file, "%99[^,],%99[^,],%d\n", library[*count].title, library[*count].author, &library[*count].publication_year) == 3) {
        (*count)++;
    }

    fclose(file);
    printf("Library loaded from file successfully!\n");
}