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
    int count;
} Library;

void addBook(Library *library, const char *title, const char *content) {
    if (library->count >= MAX_BOOKS) {
        printf("The library is overflowing with ideas!\n");
        return;
    }
    strncpy(library->books[library->count].title, title, MAX_TITLE_LENGTH);
    strncpy(library->books[library->count].content, content, MAX_CONTENT_LENGTH);
    library->count++;
    printf("A new dimension of thought is born: %s\n", title);
}

void displayBook(const Book *book) {
    printf("\n--- Book Title: %s ---\n", book->title);
    printf("%s\n", book->content);
}

void wanderThroughLibrary(const Library *library) {
    printf("Wandering through the infinite shelves...\n");
    for (int i = 0; i < library->count; i++) {
        printf("%d: %s\n", i + 1, library->books[i].title);
    }
    printf("Which book will transport you today? (0 to escape): ");
}

int main() {
    Library library = {.count = 0};

    addBook(&library, "The Color of Thought", "In the land where dreams collide, ideas dance like shadows. A canvas of imagination awaits!");
    addBook(&library, "Lost Between Pages", "Here lies a universe wrapped in paper, where every sentence blurs the lines of reality and fiction.");
    addBook(&library, "Whispers of Time", "Time bends and twirls in a waltz of stars, whispering secrets of ages long gone.");
    
    int choice;
    while (1) {
        wanderThroughLibrary(&library);
        scanf("%d", &choice);
        if (choice == 0) {
            printf("You have chosen to escape the labyrinth of stories...\n");
            break;
        }
        if (choice > 0 && choice <= library.count) {
            displayBook(&library.books[choice - 1]);
        } else {
            printf("A mirage! That book does not exist within the spiral of time...\n");
        }
    }

    printf("The library stands silent as you step outside, but the ink remains alive in your dreams.\n");
    return 0;
}