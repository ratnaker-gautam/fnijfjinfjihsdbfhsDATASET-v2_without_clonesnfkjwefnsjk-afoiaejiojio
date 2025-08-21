//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LENGTH 100
#define MAX_AUTHOR_LENGTH 50
#define MAX_PAGES 1000

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char author[MAX_AUTHOR_LENGTH];
    int pages;
} Book;

int main() {
    int numBooks = 0;
    Book library[MAX_BOOKS];

    // Initialize library with default values
    for (int i = 0; i < MAX_BOOKS; i++) {
        strcpy(library[i].title, "Unknown Title");
        strcpy(library[i].author, "Unknown Author");
        library[i].pages = 0;
    }

    // Add books to the library
    char input[100];
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        if (numBooks >= MAX_BOOKS) {
            printf("Library is full. Cannot add more books.\n");
            break;
        }
        int titleLength = strlen(input);
        if (titleLength > MAX_TITLE_LENGTH) {
            printf("Title is too long. Cannot add book.\n");
            continue;
        }
        strcpy(library[numBooks].title, input);
        printf("Enter author name: ");
        fgets(input, sizeof(input), stdin);
        int authorLength = strlen(input);
        if (authorLength > MAX_AUTHOR_LENGTH) {
            printf("Author name is too long. Cannot add book.\n");
            continue;
        }
        strcpy(library[numBooks].author, input);
        printf("Enter number of pages: ");
        scanf("%d", &library[numBooks].pages);
        numBooks++;
    }

    // Display library contents
    printf("\nLibrary Contents:\n");
    for (int i = 0; i < numBooks; i++) {
        printf("%d. %s by %s (%d pages)\n", i+1, library[i].title, library[i].author, library[i].pages);
    }

    return 0;
}