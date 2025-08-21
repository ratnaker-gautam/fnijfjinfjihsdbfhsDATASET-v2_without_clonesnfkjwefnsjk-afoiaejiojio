//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_BOOKS 10

typedef struct {
    char title[100];
    FILE *file;
} Book;

void display_menu();
void load_books(Book books[], int *book_count);
void read_book(Book *book);
void clear_console();

int main() {
    Book books[MAX_BOOKS];
    int book_count = 0;
    int choice;

    load_books(books, &book_count);

    do {
        display_menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                for (int i = 0; i < book_count; i++) {
                    printf("%d. %s\n", i + 1, books[i].title);
                }
                break;
            case 2:
                printf("Enter book number to read: ");
                int book_number;
                scanf("%d", &book_number);
                if (book_number > 0 && book_number <= book_count) {
                    read_book(&books[book_number - 1]);
                } else {
                    printf("Invalid book number!\n");
                }
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
        
    } while (choice != 3);

    for (int i = 0; i < book_count; i++) {
        fclose(books[i].file);
    }

    return 0;
}

void display_menu() {
    clear_console();
    printf("=== Simple eBook Reader ===\n");
    printf("1. List Books\n");
    printf("2. Read Book\n");
    printf("3. Exit\n");
}

void load_books(Book books[], int *book_count) {
    strcpy(books[0].title, "example_ebook_1.txt");
    books[0].file = fopen(books[0].title, "r");
    
    strcpy(books[1].title, "example_ebook_2.txt");
    books[1].file = fopen(books[1].title, "r");
    
    *book_count = 2;

    if (!books[0].file || !books[1].file) {
        printf("Error loading books. Make sure files exist.\n");
        exit(1);
    }
}

void read_book(Book *book) {
    clear_console();
    printf("Reading %s\n", book->title);
    char line[MAX_LINE_LENGTH];
    int line_number = 0;

    while (fgets(line, sizeof(line), book->file)) {
        printf("%s", line);
        line_number++;
        if (line_number % 10 == 0) {
            printf("Press Enter to continue, or type 'exit' to quit.");
            char input[10];
            fgets(input, sizeof(input), stdin);
            if (strncmp(input, "exit", 4) == 0) {
                break;
            }
        }
    }

    // Reset file pointer for next read
    fseek(book->file, 0, SEEK_SET);
    printf("End of Book: %s\nPress Enter to return to menu.", book->title);
    getchar(); // consume the leftover newline character
    getchar(); // wait for user to press Enter
}

void clear_console() {
    printf("\033[H\033[J"); // ANSI escape code to clear the console
}