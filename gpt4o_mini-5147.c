//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TITLE_LENGTH 100
#define MAX_AUTHOR_LENGTH 100
#define MAX_CONTENT_LENGTH 2048
#define MAX_EBOOKS 100

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char author[MAX_AUTHOR_LENGTH];
    char content[MAX_CONTENT_LENGTH];
} Ebook;

typedef struct {
    Ebook ebooks[MAX_EBOOKS];
    int count;
} EbookLibrary;

// Function prototypes
void addEbook(EbookLibrary *library);
void viewEbooks(EbookLibrary *library);
void searchEbook(EbookLibrary *library);
void displayMenu();

int main() {
    EbookLibrary library;
    library.count = 0;
    int choice;

    while (1) {
        displayMenu();
        scanf("%d", &choice);
        getchar(); // consume newline

        switch (choice) {
            case 1:
                addEbook(&library);
                break;
            case 2:
                viewEbooks(&library);
                break;
            case 3:
                searchEbook(&library);
                break;
            case 4:
                printf("Exiting the ebook reader. Goodbye!\n");
                exit(0);
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}

void displayMenu() {
    printf("\n--- Ebook Reader Menu ---\n");
    printf("1. Add Ebook\n");
    printf("2. View Ebooks\n");
    printf("3. Search Ebook\n");
    printf("4. Exit\n");
    printf("Enter your choice: ");
}

void addEbook(EbookLibrary *library) {
    if (library->count >= MAX_EBOOKS) {
        printf("Library is full! Cannot add more ebooks.\n");
        return;
    }

    Ebook *ebook = &library->ebooks[library->count];

    printf("Enter the title of the ebook: ");
    fgets(ebook->title, MAX_TITLE_LENGTH, stdin);
    strtok(ebook->title, "\n"); // remove newline

    printf("Enter the author of the ebook: ");
    fgets(ebook->author, MAX_AUTHOR_LENGTH, stdin);
    strtok(ebook->author, "\n"); // remove newline

    printf("Enter the content of the ebook (max 2048 characters):\n");
    fgets(ebook->content, MAX_CONTENT_LENGTH, stdin);
    strtok(ebook->content, "\n"); // remove newline

    library->count++;
    printf("Ebook added successfully!\n");
}

void viewEbooks(EbookLibrary *library) {
    if (library->count == 0) {
        printf("No ebooks available in the library.\n");
        return;
    }

    printf("\n--- List of Ebooks ---\n");
    for (int i = 0; i < library->count; i++) {
        Ebook *ebook = &library->ebooks[i];
        printf("Ebook %d:\n", i + 1);
        printf("Title: %s\n", ebook->title);
        printf("Author: %s\n", ebook->author);
        printf("Content: %s\n", ebook->content);
        printf("-------------------\n");
    }
}

void searchEbook(EbookLibrary *library) {
    if (library->count == 0) {
        printf("No ebooks available to search.\n");
        return;
    }

    char query[MAX_TITLE_LENGTH];
    printf("Enter the title or author to search: ");
    fgets(query, MAX_TITLE_LENGTH, stdin);
    strtok(query, "\n"); // remove newline

    int found = 0;
    for (int i = 0; i < library->count; i++) {
        Ebook *ebook = &library->ebooks[i];
        if (strstr(ebook->title, query) != NULL || strstr(ebook->author, query) != NULL) {
            found = 1;
            printf("Ebook Found:\n");
            printf("Title: %s\n", ebook->title);
            printf("Author: %s\n", ebook->author);
            printf("Content: %s\n", ebook->content);
            printf("-------------------\n");
        }
    }

    if (!found) {
        printf("No matching ebooks found.\n");
    }
}