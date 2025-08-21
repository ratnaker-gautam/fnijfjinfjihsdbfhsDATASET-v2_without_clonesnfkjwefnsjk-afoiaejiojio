//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 10
#define MAX_PAGE_SIZE 512

typedef struct {
    char title[100];
    char author[100];
    char content[5000]; // up to 5000 characters of content
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int count;
} Library;

void initLibrary(Library *lib) {
    lib->count = 0;
}

void addBook(Library *lib, const char *title, const char *author, const char *content) {
    if (lib->count >= MAX_BOOKS) {
        printf("Library is full! Cannot add more books.\n");
        return;
    }
    strcpy(lib->books[lib->count].title, title);
    strcpy(lib->books[lib->count].author, author);
    strcpy(lib->books[lib->count].content, content);
    lib->count++;
    printf("Book '%s' by '%s' added to library.\n", title, author);
}

void displayBooks(const Library *lib) {
    printf("\nAvailable Books:\n");
    for (int i = 0; i < lib->count; i++) {
        printf("%d: '%s' by '%s'\n", i + 1, lib->books[i].title, lib->books[i].author);
    }
}

void readBook(const Book *book) {
    int pages = (strlen(book->content) / MAX_PAGE_SIZE) + 1;
    char *contentPtr = book->content;
    
    for (int page = 1; page <= pages; page++) {
        printf("\n----- Page %d of %d -----\n", page, pages);
        printf("%.*s\n", MAX_PAGE_SIZE, contentPtr);
        contentPtr += MAX_PAGE_SIZE; // move to the next page

        if (page < pages) {
            printf("Press Enter to continue or 'q' to quit reading...");
            char input[5];
            fgets(input, sizeof(input), stdin);
            if (strcmp(input, "q\n") == 0) {
                printf("Quitting the book.\n");
                return;
            }
        }
    }
}

int main() {
    Library myLibrary;
    initLibrary(&myLibrary);

    addBook(&myLibrary, "Brave New World", "Aldous Huxley",
            "In the year 632AF, Ford, the world is controlled by a benevolent dictatorship which utilizes the latest technology to promote happiness through the suppression of individuality.");
    addBook(&myLibrary, "1984", "George Orwell",
            "It was a bright cold day in April, and the clocks were striking thirteen. Winston Smith, his chin nuzzled into his breast in an effort to escape the vile wind, slipped quickly through the glass doors of Victory Mansions.");
    
    // Menu for the user
    while (1) {
        int choice;
        displayBooks(&myLibrary);
        printf("\nChoose a book to read (1 - %d) or 0 to exit: ", myLibrary.count);
        scanf("%d", &choice);
        getchar(); // consume newline left by scanf

        if (choice == 0) {
            printf("Exiting the eBook Reader. Thank you for using it!\n");
            break;
        }
        if (choice < 1 || choice > myLibrary.count) {
            printf("Invalid choice. Please try again.\n");
            continue;
        }
        readBook(&myLibrary.books[choice - 1]);
    }
    
    return 0;
}