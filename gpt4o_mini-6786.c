//GPT-4o-mini DATASET v1.0 Category: File handling ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define BOOK_FILENAME "library_books.txt"

typedef struct {
    char title[50];
    char author[50];
    int is_borrowed; // 0 for not borrowed, 1 for borrowed
} Book;

void addBook();
void viewBooks();
void borrowBook();
void saveBooks(Book books[], int count);
int loadBooks(Book books[]);

int main() {
    int choice;

    do {
        printf("\nLibrary Management System\n");
        printf("1. Add a Book\n");
        printf("2. View All Books\n");
        printf("3. Borrow a Book\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addBook();
                break;
            case 2:
                viewBooks();
                break;
            case 3:
                borrowBook();
                break;
            case 4:
                printf("Exiting the library management system. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }
    } while (choice != 4);

    return 0;
}

void addBook() {
    FILE *file;
    Book book;
    file = fopen(BOOK_FILENAME, "a");

    if (file == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("Enter book title: ");
    getchar(); // Clear newline character from previous input
    fgets(book.title, sizeof(book.title), stdin);
    book.title[strcspn(book.title, "\n")] = 0; // Remove newline

    printf("Enter author name: ");
    fgets(book.author, sizeof(book.author), stdin);
    book.author[strcspn(book.author, "\n")] = 0; // Remove newline

    book.is_borrowed = 0; // Set book status to not borrowed

    fprintf(file, "%s,%s,%d\n", book.title, book.author, book.is_borrowed);
    fclose(file);

    printf("Book added successfully!\n");
}

void viewBooks() {
    FILE *file;
    Book books[MAX_BOOKS];
    int count = loadBooks(books);

    if (count == 0) {
        printf("No books available in the library.\n");
        return;
    }

    printf("\nList of Books:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. Title: %s, Author: %s, %s\n", 
                i + 1, books[i].title, books[i].author, 
                books[i].is_borrowed ? "Borrowed" : "Available");
    }
}

void borrowBook() {
    FILE *file;
    Book books[MAX_BOOKS];
    int count = loadBooks(books);
    int choice;

    if (count == 0) {
        printf("No books available to borrow.\n");
        return;
    }

    printf("Available books to borrow:\n");
    for (int i = 0; i < count; i++) {
        if (!books[i].is_borrowed) {
            printf("%d. %s by %s\n", i + 1, books[i].title, books[i].author);
        }
    }

    printf("Enter the number of the book you want to borrow: ");
    scanf("%d", &choice);

    if (choice < 1 || choice > count || books[choice - 1].is_borrowed) {
        printf("Invalid choice or book already borrowed!\n");
        return;
    }

    books[choice - 1].is_borrowed = 1; // Mark book as borrowed
    saveBooks(books, count);
    printf("You have borrowed \"%s\" by %s.\n", books[choice - 1].title, books[choice - 1].author);
}

void saveBooks(Book books[], int count) {
    FILE *file;
    file = fopen(BOOK_FILENAME, "w");

    if (file == NULL) {
        printf("Error opening file for saving books!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%s,%d\n", books[i].title, books[i].author, books[i].is_borrowed);
    }

    fclose(file);
}

int loadBooks(Book books[]) {
    FILE *file;
    char line[150];
    int count = 0;

    file = fopen(BOOK_FILENAME, "r");

    if (file == NULL) {
        printf("Error opening file for loading books, starting fresh.\n");
        return 0;
    }

    while (fgets(line, sizeof(line), file)) {
        if (sscanf(line, "%49[^,],%49[^,],%d", books[count].title, books[count].author, &books[count].is_borrowed) == 3) {
            count++;
        }
    }

    fclose(file);
    return count;
}