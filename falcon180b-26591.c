//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOK_SIZE 1000000 // Maximum size of a book in bytes

// Function to read a line from a file and store it in a string
char* read_line(FILE* file) {
    char* line = NULL;
    size_t len = 0;
    ssize_t read;

    while ((read = getline(&line, &len, file))!= -1) {
        if (read == 0) {
            line[--len] = '\0'; // Remove newline character
            break;
        }
    }

    return line;
}

// Function to read a book from a file and store it in memory
void read_book(FILE* file, char* book) {
    char* line = NULL;
    size_t len = 0;
    ssize_t read;

    while ((read = getline(&line, &len, file))!= -1) {
        if (read == 0) {
            line[--len] = '\0'; // Remove newline character
            break;
        }

        if (len + strlen(book) >= MAX_BOOK_SIZE) {
            printf("Error: Book is too large.\n");
            exit(1);
        }

        strcat(book, line);
        strcat(book, "\n");
    }
}

int main() {
    char filename[100];
    printf("Enter the name of the book: ");
    scanf("%s", filename);

    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: File not found.\n");
        exit(1);
    }

    char* book = malloc(MAX_BOOK_SIZE);
    memset(book, 0, MAX_BOOK_SIZE);

    read_book(file, book);
    printf("The book contains the following text:\n%s", book);

    free(book);
    fclose(file);

    return 0;
}