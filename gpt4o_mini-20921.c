//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LEN 256
#define MAX_CONTENT_LEN 1024

typedef struct {
    char title[MAX_TITLE_LEN];
    char content[MAX_CONTENT_LEN];
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int count;
} Library;

void initializeLibrary(Library *library) {
    library->count = 0;
}

void addBook(Library *library, const char *title, const char *content) {
    if (library->count < MAX_BOOKS) {
        strncpy(library->books[library->count].title, title, MAX_TITLE_LEN);
        strncpy(library->books[library->count].content, content, MAX_CONTENT_LEN);
        library->count++;
    } else {
        printf("Library is full. Cannot add more books.\n");
    }
}

void displayBooks(Library *library) {
    if (library->count == 0) {
        printf("The library is empty. Seek knowledge in the ruins.\n");
        return;
    }
    printf("Scroll through the remnants of mankind’s stories:\n");
    for (int i = 0; i < library->count; i++) {
        printf("%d. %s\n", i + 1, library->books[i].title);
    }
    printf("Choose a book to read by entering its number (1 to %d): ", library->count);
}

void readBook(Library *library, int index) {
    if (index < 0 || index >= library->count) {
        printf("Invalid choice. The echoes of the past are twisted and unclear.\n");
        return;
    }
    printf("Reading \"%s\":\n\n", library->books[index].title);
    printf("%s\n", library->books[index].content);
    printf("\nPress Enter to return to the library...\n");
    getchar(); // Wait for user input
}

void clearBuffer() {
    while (getchar() != '\n'); // Clear input buffer
}

int main() {
    Library library;
    initializeLibrary(&library);
    
    addBook(&library, "The Decrepit Planet", "In the remnants of civilization, mankind struggled to survive.");
    addBook(&library, "Whispers of the Past", "Faded memories echoed in the hearts of survivors...");
    addBook(&library, "The Fire that Consumed", "A tale of hope and despair amidst a world engulfed in flames.");
    
    while (1) {
        clearBuffer(); // Clear any leftover input
        displayBooks(&library);
        
        int choice;
        scanf("%d", &choice);
        clearBuffer(); // Clear buffer after reading integer

        if (choice == 0) {
            printf("You choose to forsake the knowledge of the past.\n");
            break;
        }
        
        readBook(&library, choice - 1);
    }

    printf("As you leave the ruins, remember the stories etched in the void of time.\n");
    return 0;
}