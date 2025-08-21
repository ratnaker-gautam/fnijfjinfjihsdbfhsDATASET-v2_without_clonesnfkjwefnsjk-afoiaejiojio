//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PAGES 100
#define PAGE_SIZE 512
#define TITLE_SIZE 100

typedef struct {
    char title[TITLE_SIZE];
    char content[MAX_PAGES][PAGE_SIZE];
    int pageCount;
} Ebook;

void loadEbook(Ebook *ebook, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open ebook file");
        exit(EXIT_FAILURE);
    }

    fgets(ebook->title, TITLE_SIZE, file);
    ebook->title[strcspn(ebook->title, "\n")] = '\0'; // Remove newline

    ebook->pageCount = 0;
    while (fgets(ebook->content[ebook->pageCount], PAGE_SIZE, file) && ebook->pageCount < MAX_PAGES) {
        ebook->content[ebook->pageCount][strcspn(ebook->content[ebook->pageCount], "\n")] = '\0'; // Remove newline
        ebook->pageCount++;
    }

    fclose(file);
}

void displayPage(Ebook *ebook, int pageNum) {
    if (pageNum < 0 || pageNum >= ebook->pageCount) {
        printf("Page number out of range\n");
        return;
    }
    printf("\n--- Page %d of %d: %s ---\n", pageNum + 1, ebook->pageCount, ebook->title);
    printf("%s\n", ebook->content[pageNum]);
}

void searchText(Ebook *ebook, const char *searchTerm) {
    printf("Searching for \"%s\" in \"%s\"...\n", searchTerm, ebook->title);
    for (int i = 0; i < ebook->pageCount; i++) {
        if (strstr(ebook->content[i], searchTerm)) {
            printf("Found on Page %d\n", i + 1);
        }
    }
}

void displayTableOfContents(Ebook *ebook) {
    printf("\n--- Table of Contents for \"%s\" ---\n", ebook->title);
    for(int i = 0; i < ebook->pageCount; i++) {
        printf("Page %d: %s\n", i + 1, ebook->content[i]);
    }
}

int main() {
    Ebook ebook;
    int currentPage = 0;
    char choice[10];
    char searchTerm[50];

    printf("Welcome to the Ebook Reader!\n");
    loadEbook(&ebook, "ebook.txt");

    while (1) {
        printf("\nCommands: [n] Next Page, [p] Previous Page, [s] Search, [t] TOC, [e] Exit\n");
        printf("Current Page: %d / %d\n", currentPage + 1, ebook.pageCount);
        printf("Your choice: ");
        fgets(choice, sizeof(choice), stdin);
        choice[strcspn(choice, "\n")] = 0; // Remove newline

        if (strcmp(choice, "n") == 0) {
            if (currentPage < ebook.pageCount - 1) {
                currentPage++;
                displayPage(&ebook, currentPage);
            } else {
                printf("You are already on the last page.\n");
            }
        } else if (strcmp(choice, "p") == 0) {
            if (currentPage > 0) {
                currentPage--;
                displayPage(&ebook, currentPage);
            } else {
                printf("You are already on the first page.\n");
            }
        } else if (strcmp(choice, "s") == 0) {
            printf("Enter search term: ");
            fgets(searchTerm, sizeof(searchTerm), stdin);
            searchTerm[strcspn(searchTerm, "\n")] = 0; // Remove newline
            searchText(&ebook, searchTerm);
        } else if (strcmp(choice, "t") == 0) {
            displayTableOfContents(&ebook);
        } else if (strcmp(choice, "e") == 0) {
            printf("Exiting the Ebook Reader. Goodbye!\n");
            break;
        } else {
            printf("Invalid command. Please try again.\n");
        }
    }

    return 0;
}