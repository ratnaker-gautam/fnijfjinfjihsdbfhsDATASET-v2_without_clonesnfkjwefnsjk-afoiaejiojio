//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TITLE 200
#define MAX_AUTHOR 100
#define MAX_CONTENT 10000
#define MAX_BOOKS 50

typedef struct {
    char title[MAX_TITLE];
    char author[MAX_AUTHOR];
    char content[MAX_CONTENT];
} Book;

void to_lowercase(char *str) {
    while (*str) {
        *str = tolower(*str);
        str++;
    }
}

void display_book(const Book *book) {
    printf("\nTitle: %s\n", book->title);
    printf("Author: %s\n", book->author);
    printf("Content:\n%s\n", book->content);
}

int search_books(Book books[], int num_books, const char *keyword) {
    int found = 0;
    char lower_keyword[MAX_TITLE];
    strcpy(lower_keyword, keyword);
    to_lowercase(lower_keyword);

    for (int i = 0; i < num_books; i++) {
        char lower_title[MAX_TITLE];
        strcpy(lower_title, books[i].title);
        to_lowercase(lower_title);

        if (strstr(lower_title, lower_keyword) != NULL) {
            display_book(&books[i]);
            found++;
        }
    }
    return found;
}

void load_books(Book books[], int *num_books) {
    FILE *file = fopen("books.txt", "r");
    if (file == NULL) {
        perror("Failed to open book file");
        exit(EXIT_FAILURE);
    }

    while (*num_books < MAX_BOOKS && 
           fscanf(file, "%199[^\n]\n%99[^\n]\n%9999[^\n]\n", 
           books[*num_books].title, 
           books[*num_books].author, 
           books[*num_books].content) != EOF) {
        (*num_books)++;
    }
    fclose(file);
}

void save_books(const Book books[], int num_books) {
    FILE *file = fopen("books.txt", "w");
    if (file == NULL) {
        perror("Failed to open book file for writing");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < num_books; i++) {
        fprintf(file, "%s\n%s\n%s\n", 
                books[i].title, 
                books[i].author, 
                books[i].content);
    }
    fclose(file);
}

void add_book(Book books[], int *num_books) {
    if (*num_books < MAX_BOOKS) {
        printf("Enter book title: ");
        fgets(books[*num_books].title, MAX_TITLE, stdin);
        books[*num_books].title[strcspn(books[*num_books].title, "\n")] = 0; // Remove newline

        printf("Enter author name: ");
        fgets(books[*num_books].author, MAX_AUTHOR, stdin);
        books[*num_books].author[strcspn(books[*num_books].author, "\n")] = 0; // Remove newline

        printf("Enter book content: ");
        fgets(books[*num_books].content, MAX_CONTENT, stdin);
        books[*num_books].content[strcspn(books[*num_books].content, "\n")] = 0; // Remove newline

        (*num_books)++;
        printf("Book added successfully!\n");
    } else {
        printf("Cannot add more books. Maximum limit reached!\n");
    }
}

void show_menu() {
    printf("\n--- eBook Reader Menu ---\n");
    printf("1. Add Book\n");
    printf("2. Search Book\n");
    printf("3. Exit\n");
    printf("Choose an option: ");
}

int main() {
    Book books[MAX_BOOKS];
    int num_books = 0;
    int choice;

    load_books(books, &num_books);

    do {
        show_menu();
        scanf("%d", &choice);
        getchar(); // Consume newline character after entering choice

        switch (choice) {
            case 1:
                add_book(books, &num_books);
                save_books(books, num_books);
                break;
            case 2: {
                char keyword[MAX_TITLE];
                printf("Enter keyword to search: ");
                fgets(keyword, MAX_TITLE, stdin);
                keyword[strcspn(keyword, "\n")] = 0; // Remove newline

                int results = search_books(books, num_books, keyword);
                if (results == 0) {
                    printf("No books found matching that keyword.\n");
                } else {
                    printf("%d book(s) found.\n", results);
                }
                break;
            }
            case 3:
                printf("Exiting the eBook Reader. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 3);

    return 0;
}