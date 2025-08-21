//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LENGTH 50
#define MAX_AUTHOR_LENGTH 50
#define MAX_CONTENT_LENGTH 5000

struct book {
    char title[MAX_TITLE_LENGTH];
    char author[MAX_AUTHOR_LENGTH];
    char content[MAX_CONTENT_LENGTH];
};

int main() {
    int numBooks;
    char filename[MAX_TITLE_LENGTH];
    struct book library[MAX_BOOKS];

    // Initialize library
    for (int i = 0; i < MAX_BOOKS; i++) {
        library[i].title[0] = '\0';
        library[i].author[0] = '\0';
        library[i].content[0] = '\0';
    }

    // Read in number of books
    printf("Enter number of books: ");
    scanf("%d", &numBooks);

    // Read in book info
    for (int i = 0; i < numBooks; i++) {
        printf("Enter title for book %d: ", i+1);
        scanf("%s", library[i].title);
        printf("Enter author for book %d: ", i+1);
        scanf("%s", library[i].author);
        printf("Enter content for book %d: ", i+1);
        scanf("%[^\n]", library[i].content);
    }

    // Read in filename
    printf("Enter filename: ");
    scanf("%s", filename);

    // Write library to file
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error: could not create file.\n");
        exit(1);
    }
    for (int i = 0; i < numBooks; i++) {
        fprintf(file, "Title: %s\n", library[i].title);
        fprintf(file, "Author: %s\n", library[i].author);
        fprintf(file, "Content:\n%s\n\n", library[i].content);
    }
    fclose(file);

    // Read library from file
    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }
    while (!feof(file)) {
        char title[MAX_TITLE_LENGTH];
        char author[MAX_AUTHOR_LENGTH];
        char content[MAX_CONTENT_LENGTH];
        fscanf(file, "Title: %s\n", title);
        fscanf(file, "Author: %s\n", author);
        fscanf(file, "Content:\n%[^\n]", content);
        printf("Title: %s\n", title);
        printf("Author: %s\n", author);
        printf("Content:\n%s\n\n", content);
    }
    fclose(file);

    return 0;
}