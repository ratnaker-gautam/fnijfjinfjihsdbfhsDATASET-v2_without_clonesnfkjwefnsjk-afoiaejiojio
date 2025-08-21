//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LENGTH 255
#define MAX_CONTENT_LENGTH 2048

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char content[MAX_CONTENT_LENGTH];
} Book;

void display_main_menu();
void load_books(Book *books, int *count);
void display_book(Book book);
void read_book(Book book);

int main() {
    Book books[MAX_BOOKS];
    int book_count = 0;
    char choice;

    load_books(books, &book_count);

    while (1) {
        display_main_menu();
        printf("Your choice: ");
        choice = getchar();
        getchar(); // Consume newline character

        if (choice == '1') {
            for (int i = 0; i < book_count; i++) {
                printf("%d. %s\n", i + 1, books[i].title);
            }
            printf("Choose a book (number): ");
            int book_index;
            scanf("%d", &book_index);
            getchar(); // Consume newline character

            if (book_index > 0 && book_index <= book_count) {
                read_book(books[book_index - 1]);
            } else {
                printf("Invalid selection. Let the shadows guide you!\n");
            }
        } else if (choice == '2') {
            printf("Exiting the matrix...\n");
            break;
        } else {
            printf("Invalid choice. Choose wisely to survive!\n");
        }
    }

    return 0;
}

void display_main_menu() {
    printf("\n--- Cyberpunk E-Book Reader ---\n");
    printf("1. Read a Book\n");
    printf("2. Exit\n");
}

void load_books(Book *books, int *count) {
    FILE *file = fopen("cyberpunk_books.txt", "r");
    if (!file) {
        fprintf(stderr, "Error: Could not open the books file. Bring a hacker!\n");
        exit(1);
    }

    while (fscanf(file, "%255[^\n]\n%2047[^\n]\n", books[*count].title, books[*count].content) != EOF) {
        (*count)++;
        if (*count >= MAX_BOOKS) break;
    }

    fclose(file);
}

void display_book(Book book) {
    printf("\nTitle: %s\n", book.title);
    printf("Content:\n%s\n", book.content);
}

void read_book(Book book) {
    display_book(book);
    printf("\nPress Enter to return to the menu...\n");
    getchar(); // Wait for user input
}