//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 10
#define MAX_TITLE_LENGTH 100
#define MAX_AUTHOR_LENGTH 100
#define MAX_CONTENT_LENGTH 1000

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char author[MAX_AUTHOR_LENGTH];
    char content[MAX_CONTENT_LENGTH];
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int count;
} Library;

void initializeLibrary(Library *library) {
    library->count = 0;
}

void addBook(Library *library) {
    if (library->count >= MAX_BOOKS) {
        printf("Verily, thou hast reached the limit of tomes within this library!\n");
        return;
    }
    printf("Pray, enter the title of the tome: ");
    getchar(); // clear input buffer
    fgets(library->books[library->count].title, MAX_TITLE_LENGTH, stdin);
    library->books[library->count].title[strcspn(library->books[library->count].title, "\n")] = 0; // remove new line
    
    printf("Who hath penned this grand work? ");
    fgets(library->books[library->count].author, MAX_AUTHOR_LENGTH, stdin);
    library->books[library->count].author[strcspn(library->books[library->count].author, "\n")] = 0; // remove new line

    printf("Pray, enlighten us with the content of this tome: ");
    fgets(library->books[library->count].content, MAX_CONTENT_LENGTH, stdin);
    library->books[library->count].content[strcspn(library->books[library->count].content, "\n")] = 0; // remove new line

    printf("The tome hath been inscribed into the library!\n");
    library->count++;
}

void displayBooks(Library *library) {
    if (library->count == 0) {
        printf("Nay, there are no tomes in the library.\n");
        return;
    }
    printf("Behold, the collection of tomes in this library:\n");
    for (int i = 0; i < library->count; i++) {
        printf("Tome %d: %s by %s\n", i + 1, library->books[i].title, library->books[i].author);
    }
}

void readBook(Library *library) {
    int selection;
    printf("Which tome wouldst thou like to read? (1 to %d): ", library->count);
    scanf("%d", &selection);

    if (selection < 1 || selection > library->count) {
        printf("Alas! This tome doth not exist in our library.\n");
        return;
    }

    printf("Thou art now reading '%s' by %s:\n", library->books[selection - 1].title, library->books[selection - 1].author);
    printf("%s\n", library->books[selection - 1].content);
}

void displayMenu() {
    printf("\n--- The Grand Library Menu ---\n");
    printf("1. Add a new tome\n");
    printf("2. Display all tomes\n");
    printf("3. Read a tome\n");
    printf("4. Exit\n");
    printf("-----------------------------\n");
}

int main() {
    Library library;
    initializeLibrary(&library);
    int choice;

    while (1) {
        displayMenu();
        printf("Choose thy fate: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addBook(&library);
                break;
            case 2:
                displayBooks(&library);
                break;
            case 3:
                readBook(&library);
                break;
            case 4:
                printf("Farewell! May thy quests be fruitful!\n");
                exit(0);
            default:
                printf("Verily, that choice dost not exist. Choose wisely!\n");
        }
    }

    return 0;
}