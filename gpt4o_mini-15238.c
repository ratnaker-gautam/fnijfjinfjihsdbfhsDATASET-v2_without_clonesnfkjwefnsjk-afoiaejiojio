//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a Book
typedef struct {
    char title[100];
    char author[100];
    int year;
    float price;
} Book;

// Function prototypes
void addBook(Book *library, int *count);
void displayBooks(Book *library, int count);
void searchBook(Book *library, int count);
void saveLibrary(Book *library, int count);
void loadLibrary(Book *library, int *count);

int main() {
    int choice;
    Book library[100];
    int count = 0;

    loadLibrary(library, &count);

    do {
        printf("\n====================\n");
        printf("Library Menu\n");
        printf("====================\n");
        printf("1. Add Book\n");
        printf("2. Display Books\n");
        printf("3. Search Book\n");
        printf("4. Save Library\n");
        printf("5. Exit\n");
        printf("====================\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Clear newline character from input buffer

        switch (choice) {
            case 1:
                addBook(library, &count);
                break;
            case 2:
                displayBooks(library, count);
                break;
            case 3:
                searchBook(library, count);
                break;
            case 4:
                saveLibrary(library, count);
                break;
            case 5:
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}

// Function to add a Book to the library
void addBook(Book *library, int *count) {
    if (*count >= 100) {
        printf("Library is full, cannot add more books.\n");
        return;
    }

    printf("Enter book title: ");
    fgets(library[*count].title, 100, stdin);
    library[*count].title[strcspn(library[*count].title, "\n")] = 0; // Remove newline

    printf("Enter author name: ");
    fgets(library[*count].author, 100, stdin);
    library[*count].author[strcspn(library[*count].author, "\n")] = 0;

    printf("Enter year of publication: ");
    scanf("%d", &library[*count].year);
    printf("Enter price: ");
    scanf("%f", &library[*count].price);
    getchar(); // Clear newline character from input buffer

    (*count)++;
    printf("Book added successfully!\n");
}

// Function to display all Books in the library
void displayBooks(Book *library, int count) {
    if (count == 0) {
        printf("No books in the library.\n");
        return;
    }

    printf("\nList of Books:\n");
    for (int i = 0; i < count; i++) {
        printf("Title: %s\n", library[i].title);
        printf("Author: %s\n", library[i].author);
        printf("Year: %d\n", library[i].year);
        printf("Price: %.2f\n", library[i].price);
        printf("----------------------\n");
    }
}

// Function to search for a Book by title
void searchBook(Book *library, int count) {
    char searchTitle[100];
    printf("Enter title to search: ");
    fgets(searchTitle, 100, stdin);
    searchTitle[strcspn(searchTitle, "\n")] = 0; // Remove newline

    int found = 0;
    for (int i = 0; i < count; i++) {
        if (strcmp(library[i].title, searchTitle) == 0) {
            printf("Book found!\n");
            printf("Title: %s\n", library[i].title);
            printf("Author: %s\n", library[i].author);
            printf("Year: %d\n", library[i].year);
            printf("Price: %.2f\n", library[i].price);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Book not found.\n");
    }
}

// Function to save the library to a file
void saveLibrary(Book *library, int count) {
    FILE *file = fopen("library.txt", "w");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        fprintf(file, "%s;%s;%d;%.2f\n", library[i].title, library[i].author, library[i].year, library[i].price);
    }
    fclose(file);
    printf("Library saved successfully!\n");
}

// Function to load the library from a file
void loadLibrary(Book *library, int *count) {
    FILE *file = fopen("library.txt", "r");
    if (file == NULL) {
        printf("No previous library found, starting fresh.\n");
        return;
    }

    while (fscanf(file, "%99[^;];%99[^;];%d;%f\n", library[*count].title, library[*count].author, &library[*count].year, &library[*count].price) != EOF) {
        (*count)++;
    }
    fclose(file);
    printf("Library loaded successfully!\n");
}