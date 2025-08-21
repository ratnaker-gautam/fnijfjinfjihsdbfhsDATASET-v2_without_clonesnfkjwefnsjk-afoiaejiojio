//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define TITLE_LENGTH 100
#define AUTHOR_LENGTH 100

typedef struct {
    char title[TITLE_LENGTH];
    char author[AUTHOR_LENGTH];
    int year;
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int count;
} BookCollection;

void initCollection(BookCollection *collection) {
    collection->count = 0;
}

int addBook(BookCollection *collection, const char *title, const char *author, int year) {
    if (collection->count >= MAX_BOOKS) {
        printf("Unable to add more books, collection is full.\n");
        return -1;
    }

    strncpy(collection->books[collection->count].title, title, TITLE_LENGTH);
    strncpy(collection->books[collection->count].author, author, AUTHOR_LENGTH);
    collection->books[collection->count].year = year;
    collection->count++;

    printf("Book added: %s by %s, %d\n", title, author, year);
    return 0;
}

void displayBooks(const BookCollection *collection) {
    printf("Book Collection:\n");
    for (int i = 0; i < collection->count; ++i) {
        printf("%d. %s by %s (%d)\n", i + 1, collection->books[i].title, collection->books[i].author, collection->books[i].year);
    }
}

void searchBook(const BookCollection *collection, const char *keyword) {
    printf("Searching for books containing: %s\n", keyword);
    int found = 0;
    for (int i = 0; i < collection->count; ++i) {
        if (strstr(collection->books[i].title, keyword) || strstr(collection->books[i].author, keyword)) {
            printf("Found: %s by %s (%d)\n", collection->books[i].title, collection->books[i].author, collection->books[i].year);
            found = 1;
        }
    }
    if (!found) {
        printf("No books found containing: %s\n", keyword);
    }
}

void deleteBook(BookCollection *collection, const char *title) {
    for (int i = 0; i < collection->count; ++i) {
        if (strcmp(collection->books[i].title, title) == 0) {
            for (int j = i; j < collection->count - 1; ++j) {
                collection->books[j] = collection->books[j + 1];
            }
            collection->count--;
            printf("Book deleted: %s\n", title);
            return;
        }
    }
    printf("Book not found: %s\n", title);
}

void saveCollectionToFile(const BookCollection *collection, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("Could not open file for writing: %s\n", filename);
        return;
    }
    
    for (int i = 0; i < collection->count; ++i) {
        fprintf(file, "%s|%s|%d\n", collection->books[i].title, collection->books[i].author, collection->books[i].year);
    }
    
    fclose(file);
    printf("Collection saved to %s\n", filename);
}

void loadCollectionFromFile(BookCollection *collection, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Could not open file for reading: %s\n", filename);
        return;
    }
    
    char line[256];
    while (fgets(line, sizeof(line), file)) {
        char title[TITLE_LENGTH], author[AUTHOR_LENGTH];
        int year;
        sscanf(line, "%[^|]|%[^|]|%d", title, author, &year);
        addBook(collection, title, author, year);
    }
    
    fclose(file);
    printf("Collection loaded from %s\n", filename);
}

int main() {
    BookCollection collection;
    initCollection(&collection);
    
    int choice;
    char title[TITLE_LENGTH], author[AUTHOR_LENGTH], keyword[TITLE_LENGTH], filename[100];
    int year;

    do {
        printf("\n--- Book Collection Menu ---\n");
        printf("1. Add Book\n");
        printf("2. Display Books\n");
        printf("3. Search Book\n");
        printf("4. Delete Book\n");
        printf("5. Save Collection\n");
        printf("6. Load Collection\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // consume newline

        switch (choice) {
            case 1:
                printf("Enter book title: ");
                fgets(title, TITLE_LENGTH, stdin);
                title[strcspn(title, "\n")] = 0; // remove newline
                printf("Enter author: ");
                fgets(author, AUTHOR_LENGTH, stdin);
                author[strcspn(author, "\n")] = 0; // remove newline
                printf("Enter year: ");
                scanf("%d", &year);
                addBook(&collection, title, author, year);
                break;
            case 2:
                displayBooks(&collection);
                break;
            case 3:
                printf("Enter keyword to search: ");
                fgets(keyword, TITLE_LENGTH, stdin);
                keyword[strcspn(keyword, "\n")] = 0; // remove newline
                searchBook(&collection, keyword);
                break;
            case 4:
                printf("Enter book title to delete: ");
                fgets(title, TITLE_LENGTH, stdin);
                title[strcspn(title, "\n")] = 0; // remove newline
                deleteBook(&collection, title);
                break;
            case 5:
                printf("Enter filename to save: ");
                fgets(filename, 100, stdin);
                filename[strcspn(filename, "\n")] = 0; // remove newline
                saveCollectionToFile(&collection, filename);
                break;
            case 6:
                printf("Enter filename to load: ");
                fgets(filename, 100, stdin);
                filename[strcspn(filename, "\n")] = 0; // remove newline
                loadCollectionFromFile(&collection, filename);
                break;
            case 0:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 0);

    return 0;
}