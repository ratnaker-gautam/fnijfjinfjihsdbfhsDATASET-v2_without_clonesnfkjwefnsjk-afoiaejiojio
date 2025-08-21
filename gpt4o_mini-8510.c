//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LENGTH 256
#define MAX_CONTENT_LENGTH 1024 * 10 // 10 KB for simplicity

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char author[MAX_TITLE_LENGTH];
    char content[MAX_CONTENT_LENGTH];
} Ebook;

Ebook library[MAX_BOOKS];
int book_count = 0;

// Function declarations
void addBook();
void viewBooks();
void readBook(int index);
int findBookByTitle(const char *title);

void paranoid_check() {
    // Checking sanity: Are we over the book limit?
    if (book_count > MAX_BOOKS) {
        fprintf(stderr, "Too many books! What dark forces are at work?\n");
        exit(EXIT_FAILURE);
    }
}

void addBook() {
    paranoid_check();
    
    printf("Enter book title: ");
    fgets(library[book_count].title, MAX_TITLE_LENGTH, stdin);
    library[book_count].title[strcspn(library[book_count].title, "\n")] = '\0'; // Remove newline

    printf("Enter book author: ");
    fgets(library[book_count].author, MAX_TITLE_LENGTH, stdin);
    library[book_count].author[strcspn(library[book_count].author, "\n")] = '\0'; // Remove newline

    printf("Enter book content (up to %d characters): \n", MAX_CONTENT_LENGTH);
    fgets(library[book_count].content, MAX_CONTENT_LENGTH, stdin);
    library[book_count].content[strcspn(library[book_count].content, "\n")] = '\0'; // Remove newline

    book_count++;
    printf("\"%s\" by %s added to your library.\n", library[book_count-1].title, library[book_count-1].author);
}

void viewBooks() {
    if (book_count == 0) {
        printf("Your library is empty. Are you hiding secrets?\n");
        return;
    }

    printf("Books in your library:\n");
    for (int i = 0; i < book_count; i++) {
        printf("%d: \"%s\" by %s\n", i + 1, library[i].title, library[i].author);
    }
}

void readBook(int index) {
    if (index < 0 || index >= book_count) {
        printf("That book doesn't exist. Are you trying to deceive me?\n");
        return;
    }

    printf("Reading \"%s\" by %s:\n", library[index].title, library[index].author);
    printf("%s\n", library[index].content);
}

int findBookByTitle(const char *title) {
    for (int i = 0; i < book_count; i++) {
        if (strcmp(library[i].title, title) == 0) {
            return i;
        }
    }
    return -1;
}

int main() {
    int choice;
    char title_search[MAX_TITLE_LENGTH];

    do {
        printf("\n--- Ebook Reader ---\n");
        printf("1. Add Book\n");
        printf("2. View Books\n");
        printf("3. Read Book\n");
        printf("4. Exit\n");
        printf("Choose an option (1-4): ");
        scanf("%d", &choice);
        getchar(); // Clear newline from input buffer

        switch (choice) {
            case 1:
                addBook();
                break;
            case 2:
                viewBooks();
                break;
            case 3:
                printf("Enter the title of the book to read: ");
                fgets(title_search, MAX_TITLE_LENGTH, stdin);
                title_search[strcspn(title_search, "\n")] = '\0'; // Remove newline

                int index = findBookByTitle(title_search);
                readBook(index);
                break;
            case 4:
                printf("Exiting... But who knows what lies ahead?\n");
                break;
            default:
                printf("Invalid choice. Are you trying to confuse me?\n");
                break;
        }
    } while (choice != 4);

    return 0;
}