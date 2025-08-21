//MISTRAL-7B DATASET v1.0 Category: Ebook reader ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_LINE_LENGTH 100
#define MAX_NUM_BOOKS 5
#define BOOK_TITLE_LENGTH 50
#define BOOK_FILE_NAME_LENGTH 50

typedef struct {
    char title[BOOK_TITLE_LENGTH];
    char filename[BOOK_FILE_NAME_LENGTH];
} Book;

Book books[MAX_NUM_BOOKS];
int num_books = 0;

void read_book(int index) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    int c;

    fp = fopen(books[index].filename, "r");
    if (fp == NULL) {
        printf("Error: Unable to open file %s\n", books[index].filename);
        return;
    }

    while ((c = fgetc(fp)) != EOF) {
        putchar(c);
    }

    fclose(fp);
}

int main() {
    int i, choice;

    strcpy(books[0].title, "The Great Gatsby");
    strcpy(books[0].filename, "gatsby.txt");
    strcpy(books[1].title, "To Kill a Mockingbird");
    strcpy(books[1].filename, "mockingbird.txt");

    num_books = 2;

    while (1) {
        printf("\nCEbook Reader\n");
        printf("-------------------------\n");
        printf("1. Display menu\n");
        printf("2. Read a book\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("\nCEbook Reader Menu:\n");
                for (i = 0; i < num_books; i++) {
                    printf("%d. %s\n", i+1, books[i].title);
                }
                break;
            case 2:
                if (num_books == 0) {
                    printf("No books to read.\n");
                    break;
                }
                printf("Select a book to read: ");
                scanf("%d", &choice);
                choice--;
                read_book(choice);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}