//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PAGES 5
#define PAGE_SIZE 256

// Structure to represent a book
typedef struct {
    char title[50];
    char author[50];
    char pages[MAX_PAGES][PAGE_SIZE];
} Book;

void initializeBook(Book *book, const char *title, const char *author) {
    strncpy(book->title, title, sizeof(book->title));
    strncpy(book->author, author, sizeof(book->author));

    // Initialize the story pages inspired by "Romeo and Juliet"
    strncpy(book->pages[0], "Act 1:\nIn fair Verona, where we lay our scene,\nTwo households, both alike in dignity...",
            PAGE_SIZE);
    strncpy(book->pages[1], "Act 2:\nO, she doth teach the torches to burn bright!\nIt seems she hangs upon the cheek of night.",
            PAGE_SIZE);
    strncpy(book->pages[2], "Act 3:\nBut, soft! What light through yonder window breaks?\nIt is the east, and Juliet is the sun.",
            PAGE_SIZE);
    strncpy(book->pages[3], "Act 4:\nA plague o' both your houses!\nThey have made worms' meat of me: I have had my share of this.",
            PAGE_SIZE);
    strncpy(book->pages[4], "Act 5:\nFor never was a story of more woe\nThan this of Juliet and her Romeo.",
            PAGE_SIZE);
}

void displayPage(const Book *book, int pageIndex) {
    printf("\n--- %s by %s ---\n", book->title, book->author);
    printf("Page %d:\n%s\n", pageIndex + 1, book->pages[pageIndex]);
}

int main() {
    Book myBook;
    int currentPage = 0;
    char choice[10];

    initializeBook(&myBook, "Romeo and Juliet", "William Shakespeare");

    printf("Welcome to the Ebook Reader!\n");
    printf("You are about to embark on the journey of '%s' by '%s'.\n", myBook.title, myBook.author);

    while (1) {
        displayPage(&myBook, currentPage);
        
        if (currentPage == 0) {
            printf("Type 'next' to go forward, or 'exit' to leave.\n");
        } else if (currentPage == MAX_PAGES - 1) {
            printf("Type 'back' to go backward, or 'exit' to leave.\n");
        } else {
            printf("Type 'next' to go forward, 'back' to go backward, or 'exit' to leave.\n");
        }

        fgets(choice, sizeof(choice), stdin);
        choice[strcspn(choice, "\n")] = 0; // Remove newline character

        if (strcmp(choice, "next") == 0) {
            if (currentPage < MAX_PAGES - 1) {
                currentPage++;
            } else {
                printf("Alas! You are at the last page.\n");
            }
        } else if (strcmp(choice, "back") == 0) {
            if (currentPage > 0) {
                currentPage--;
            } else {
                printf("Lo! You are at the first page.\n");
            }
        } else if (strcmp(choice, "exit") == 0) {
            printf("Farewell! Until we meet again...\n");
            break;
        } else {
            printf("Invalid choice, dear reader. Please choose wisely!\n");
        }
    }
    
    return 0;
}