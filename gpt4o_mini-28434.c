//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 10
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
    if (library->count < MAX_BOOKS) {
        strncpy(library->books[library->count].title, title, MAX_TITLE_LENGTH);
        strncpy(library->books[library->count].content, content, MAX_CONTENT_LENGTH);
        library->count++;
    } else {
        printf("The library is a black hole; it can consume no more books!\n");
    }
}

void displayBooks(Library *library) {
    if (library->count == 0) {
        printf("The library is a desert, barren and empty, waiting for imagination.\n");
        return;
    }
    printf("Books in the Library of Dreams:\n");
    for (int i = 0; i < library->count; i++) {
        printf("%d. %s\n", i + 1, library->books[i].title);
    }
}

void readBook(Library *library, int index) {
    if (index >= 0 && index < library->count) {
        printf("\n--- Reading \"%s\" ---\n", library->books[index].title);
        printf("%s\n", library->books[index].content);
        printf("--- End of \"%s\" ---\n\n", library->books[index].title);
    } else {
        printf("A fog envelops your senses; the book you seek is lost in the nebulous void.\n");
    }
}

void whimsicalMenu() {
    printf("Welcome to the Library of Surreal Whispers!\n");
    printf("1. Display Books\n");
    printf("2. Read a Book\n");
    printf("3. Add a Book\n");
    printf("4. Exit to the Realm of Nonsense\n");
    printf("Choose your path among the dreams: ");
}

int main() {
    Library library = { .count = 0 };
    
    addBook(&library, "The Clockwork Orange Tree", "In a grove where time ticks backward, orange trees bloom with secrets of forgotten moments.");
    addBook(&library, "The Cosmic Symphony", "Every star is a note, every whisper of the wind a melody in the grand cosmic orchestra of existence.");
    addBook(&library, "The Melancholy of a Floating Elephant", "An elephant drifts through the heavens, its sighs like soft clouds of tuna salad, pondering the taste of rain.");
    
    int choice;
    while (1) {
        whimsicalMenu();
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                displayBooks(&library);
                break;
            case 2: {
                int bookIndex;
                printf("Select the book number you wish to read: ");
                scanf("%d", &bookIndex);
                readBook(&library, bookIndex - 1);
                break;
            }
            case 3: {
                char title[MAX_TITLE_LENGTH];
                char content[MAX_CONTENT_LENGTH];

                printf("Title of the book to be added? Sounds echoing in your mind: ");
                getchar(); // Clear the newline character from buffer
                fgets(title, MAX_TITLE_LENGTH, stdin);
                title[strcspn(title, "\n")] = 0; // Remove newline character

                printf("Content of the book? Let your thoughts dance on the page: ");
                fgets(content, MAX_CONTENT_LENGTH, stdin);
                content[strcspn(content, "\n")] = 0; // Remove newline character

                addBook(&library, title, content);
                break;
            }
            case 4:
                printf("You have chosen to drift away into the vast ocean of the absurd. Farewell, dear dreamer!\n");
                return 0;
            default:
                printf("Reality slips through your hands; please choose a valid path.\n");
        }

        printf("\nWould you like to explore further? (1 for Yes, 0 for No): ");
        int continueChoice;
        scanf("%d", &continueChoice);
        if (!continueChoice) break;
    }

    return 0;
}