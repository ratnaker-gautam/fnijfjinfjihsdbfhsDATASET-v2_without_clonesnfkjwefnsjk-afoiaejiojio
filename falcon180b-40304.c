//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_BOOKS 10
#define MAX_TITLE_LENGTH 100
#define MAX_AUTHOR_LENGTH 50
#define MAX_PAGE_COUNT 1000

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char author[MAX_AUTHOR_LENGTH];
    int page_count;
} Book;

int main() {
    Book library[MAX_BOOKS];
    int num_books = 0;

    // initialize library with default values
    for (int i = 0; i < MAX_BOOKS; i++) {
        strcpy(library[i].title, "Unknown");
        strcpy(library[i].author, "Unknown");
        library[i].page_count = 0;
    }

    // read in books from file
    FILE *file = fopen("books.txt", "r");
    if (file == NULL) {
        printf("Error: could not open books.txt\n");
        return 1;
    }

    char line[100];
    while (fgets(line, sizeof(line), file)!= NULL) {
        if (num_books >= MAX_BOOKS) {
            printf("Error: library is full\n");
            break;
        }

        char *title = strtok(line, ",");
        char *author = strtok(NULL, ",");
        int page_count = atoi(strtok(NULL, ","));

        strncpy(library[num_books].title, title, MAX_TITLE_LENGTH);
        strncpy(library[num_books].author, author, MAX_AUTHOR_LENGTH);
        library[num_books].page_count = page_count;

        num_books++;
    }

    fclose(file);

    // display library contents
    printf("\nLibrary Contents:\n");
    for (int i = 0; i < num_books; i++) {
        printf("%d. %s by %s (%d pages)\n", i+1, library[i].title, library[i].author, library[i].page_count);
    }

    return 0;
}