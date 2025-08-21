//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PAGES 100
#define MAX_LINE_LENGTH 256
#define BOOK_TITLE "A Journey Through the Cosmos"

typedef struct {
    char *pages[MAX_PAGES];
    int total_pages;
} Ebook;

void initEbook(Ebook *book) {
    book->total_pages = 0;
}

void addPage(Ebook *book, const char *content) {
    if (book->total_pages < MAX_PAGES) {
        book->pages[book->total_pages] = malloc(strlen(content) + 1);
        strcpy(book->pages[book->total_pages], content);
        book->total_pages++;
    } else {
        printf("Maximum pages reached!\n");
    }
}

void freeEbook(Ebook *book) {
    for (int i = 0; i < book->total_pages; i++) {
        free(book->pages[i]);
    }
}

void displayPage(Ebook *book, int page_number) {
    if (page_number < 0 || page_number >= book->total_pages) {
        printf("Page number out of bounds!\n");
        return;
    }
    printf("\n--- Page %d of %d: %s ---\n", page_number + 1, book->total_pages, BOOK_TITLE);
    printf("%s\n", book->pages[page_number]);
    printf("---------------------------\n");
}

void searchContent(Ebook *book, const char *query) {
    int found = 0;
    printf("\nSearching for: '%s'\n", query);
    for (int i = 0; i < book->total_pages; i++) {
        if (strstr(book->pages[i], query)) {
            printf("Found on Page %d: %s\n", i + 1, book->pages[i]);
            found = 1;
        }
    }
    if (!found) {
        printf("No results found for '%s'.\n", query);
    }
}

void mainMenu(Ebook *book) {
    int choice, page = 0;
    char query[MAX_LINE_LENGTH];
    
    while (1) {
        printf("\n=== Ebook Reader Menu ===\n");
        printf("1. Show Current Page\n");
        printf("2. Next Page\n");
        printf("3. Previous Page\n");
        printf("4. Search Content\n");
        printf("5. Exit\n");
        printf("=========================\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                displayPage(book, page);
                break;
            case 2:
                if (page < book->total_pages - 1) {
                    page++;
                } else {
                    printf("You are already on the last page.\n");
                }
                break;
            case 3:
                if (page > 0) {
                    page--;
                } else {
                    printf("You are already on the first page.\n");
                }
                break;
            case 4:
                printf("Enter search term: ");
                getchar(); // Consume newline
                fgets(query, MAX_LINE_LENGTH, stdin);
                query[strcspn(query, "\n")] = 0; // Remove newline
                searchContent(book, query);
                break;
            case 5:
                return;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
}

int main() {
    Ebook myBook;
    
    initEbook(&myBook);
    
    // Add similar pages to the ebook
    addPage(&myBook, "In the beginning, the cosmos was all void. Darkness stretched endlessly.");
    addPage(&myBook, "From the void arose stars and planets, swirling together in a grand ballet.");
    addPage(&myBook, "This is a glimpse into the mysteries of space, time, and existence.");
    addPage(&myBook, "Let your imagination soar as we explore galaxies far beyond our own.");
    addPage(&myBook, "What is time but a river flowing through the tapestry of reality?");
    addPage(&myBook, "The universe is not just a vast emptiness, but a playground of possibilities.");
    
    printf("Welcome to %s\n", BOOK_TITLE);
    mainMenu(&myBook);
    
    freeEbook(&myBook);
    return 0;
}