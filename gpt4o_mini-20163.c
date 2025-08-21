//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LENGTH 100
#define MAX_CONTENT_LENGTH 1000

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char content[MAX_CONTENT_LENGTH];
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int total;
} Library;

void initializeLibrary(Library *library) {
    library->total = 0;
}

void addBook(Library *library, const char *title, const char *content) {
    if (library->total >= MAX_BOOKS) {
        printf("The library is full of paradoxes and can't hold more truths.\n");
        return;
    }
    strcpy(library->books[library->total].title, title);
    strcpy(library->books[library->total].content, content);
    library->total++;
    printf("A new book landed on the shelf like a feather on a soap bubble: %s\n", title);
}

void readBook(const Book *book) {
    printf("\n--- %s ---\n", book->title);
    printf("%s\n", book->content);
}

void bizarreMenu() {
    printf("Select an option from this banana peel of a menu:\n");
    printf("1. Add a book\n");
    printf("2. Read a book\n");
    printf("3. Exit\n");
}

int main() {
    Library library;
    initializeLibrary(&library);
    
    char title[MAX_TITLE_LENGTH], content[MAX_CONTENT_LENGTH];
    int choice;

    while (1) {
        bizarreMenu();
        printf("Your choice: ");
        scanf("%d", &choice);
        getchar(); // to consume the newline left by scanf

        switch (choice) {
            case 1:
                if (library.total < MAX_BOOKS) {
                    printf("Enter the book title (a spark in the void): ");
                    fgets(title, sizeof(title), stdin);
                    title[strcspn(title, "\n")] = 0; // Remove newline
                    printf("Now, spill the words of wisdom (the content):\n");
                    fgets(content, sizeof(content), stdin);
                    content[strcspn(content, "\n")] = 0; // Remove newline
                    addBook(&library, title, content);
                }
                break;
            case 2:
                if (library.total == 0) {
                    printf("The shelves echo with silence, for there are no books here.\n");
                } else {
                    printf("Select a book by number (dancing on the edge of reason):\n");
                    for (int i = 0; i < library.total; i++) {
                        printf("%d: %s\n", i + 1, library.books[i].title);
                    }
                    int bookNumber;
                    printf("Your choice: ");
                    scanf("%d", &bookNumber);
                    if (bookNumber > 0 && bookNumber <= library.total) {
                        readBook(&library.books[bookNumber - 1]);
                    } else {
                        printf("A number outside the realm of existence was given.\n");
                    }
                }
                break;
            case 3:
                printf("You have chosen to drift away like a dream at dawn...\n");
                exit(0);
            default:
                printf("In the kaleidoscope of choices, your selection was a bit askew.\n");
        }
    }

    return 0;
}