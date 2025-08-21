//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LENGTH 256
#define MAX_AUTHOR_LENGTH 256
#define MAX_CONTENT_LENGTH 4096

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char author[MAX_AUTHOR_LENGTH];
    char content[MAX_CONTENT_LENGTH];
} Book;

int bookCount = 0;
Book library[MAX_BOOKS];

void addBook() {
    if (bookCount >= MAX_BOOKS) {
        printf("Library is full! Cannot add more books.\n");
        return;
    }

    Book newBook;

    printf("Enter the title of the book: ");
    fgets(newBook.title, MAX_TITLE_LENGTH, stdin);
    strtok(newBook.title, "\n"); // Remove newline character

    printf("Enter the author of the book: ");
    fgets(newBook.author, MAX_AUTHOR_LENGTH, stdin);
    strtok(newBook.author, "\n"); // Remove newline character

    printf("Enter the content of the book (max %d characters):\n", MAX_CONTENT_LENGTH);
    fgets(newBook.content, MAX_CONTENT_LENGTH, stdin);
    strtok(newBook.content, "\n"); // Remove newline character

    library[bookCount] = newBook;
    bookCount++;
    printf("Book added successfully.\n");
}

void viewBooks() {
    if (bookCount == 0) {
        printf("No books in the library.\n");
        return;
    }

    printf("Books in the library:\n");
    for (int i = 0; i < bookCount; i++) {
        printf("%d. %s by %s\n", i + 1, library[i].title, library[i].author);
    }
}

void readBook(int index) {
    if (index < 0 || index >= bookCount) {
        printf("Invalid book selection.\n");
        return;
    }

    printf("You are reading: %s by %s\n", library[index].title, library[index].author);
    printf("Content:\n%s\n", library[index].content);
}

void paranoidMode() {
    char pass[20];
    printf("Enter the password to enter paranoid mode: ");
    fgets(pass, sizeof(pass), stdin);
    strtok(pass, "\n"); // Remove newline character

    if (strcmp(pass, "secretpass") != 0) {
        printf("Access denied! Incorrect password.\n");
        return;
    }

    printf("Welcome to Paranoid Mode! Here, you'll learn how to create an even more secure ebook reader.\n");
    printf("Keep your data safeguarded and trust nothing around you!\n");
    // Implementation of paranoid functions can go here (e.g., encrypting book content)
}

void saveLibrary(const char* filename) {
    FILE* file = fopen(filename, "wb");
    if (!file) {
        printf("Error opening file for saving.\n");
        return;
    }
    fwrite(&bookCount, sizeof(int), 1, file);
    fwrite(library, sizeof(Book), bookCount, file);
    fclose(file);
    printf("Library saved successfully to %s.\n", filename);
}

void loadLibrary(const char* filename) {
    FILE* file = fopen(filename, "rb");
    if (!file) {
        printf("Error opening file for loading.\n");
        return;
    }
    fread(&bookCount, sizeof(int), 1, file);
    fread(library, sizeof(Book), bookCount, file);
    fclose(file);
    printf("Library loaded successfully from %s.\n", filename);
}

void displayMenu() {
    printf("\nEbook Reader Menu:\n");
    printf("1. Add Book\n");
    printf("2. View Books\n");
    printf("3. Read Book\n");
    printf("4. Enter Paranoid Mode\n");
    printf("5. Save Library\n");
    printf("6. Load Library\n");
    printf("7. Exit\n");
}

int main() {
    int choice, index;
    char filename[MAX_TITLE_LENGTH];

    while (1) {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Consume newline character

        switch (choice) {
            case 1:
                addBook();
                break;
            case 2:
                viewBooks();
                break;
            case 3:
                printf("Select the book number to read: ");
                scanf("%d", &index);
                getchar(); // Consume newline character
                readBook(index - 1);
                break;
            case 4:
                paranoidMode();
                break;
            case 5:
                printf("Enter the filename to save the library: ");
                fgets(filename, MAX_TITLE_LENGTH, stdin);
                strtok(filename, "\n"); // Remove newline character
                saveLibrary(filename);
                break;
            case 6:
                printf("Enter the filename to load the library: ");
                fgets(filename, MAX_TITLE_LENGTH, stdin);
                strtok(filename, "\n"); // Remove newline character
                loadLibrary(filename);
                break;
            case 7:
                printf("Exiting program...\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    }

    return 0;
}