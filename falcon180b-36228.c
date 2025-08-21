//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_BOOK_SIZE 1000
#define MAX_BOOK_NAME_LENGTH 50

typedef struct {
    char name[MAX_BOOK_NAME_LENGTH];
    char author[MAX_BOOK_NAME_LENGTH];
    char content[MAX_BOOK_SIZE];
    int pageNumber;
} Book;

void printBook(Book* book) {
    printf("Name: %s\n", book->name);
    printf("Author: %s\n", book->author);
    printf("Page Number: %d\n", book->pageNumber);
}

int main() {
    Book book;
    strcpy(book.name, "The Great Gatsby");
    strcpy(book.author, "F. Scott Fitzgerald");

    int choice;
    int pageNumber = 1;
    char input[MAX_BOOK_SIZE];
    bool quit = false;

    while(!quit) {
        printf("Enter your choice:\n");
        printf("1. Read\n");
        printf("2. Quit\n");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter the number of pages you want to read:\n");
                scanf("%d", &pageNumber);

                if(pageNumber > strlen(book.content)) {
                    printf("You cannot read more than %d pages.\n", strlen(book.content));
                } else {
                    printf("Reading...\n");
                    for(int i=0; i<pageNumber; i++) {
                        printf("%c", book.content[i]);
                    }
                    printf("\n");
                }
                break;
            case 2:
                quit = true;
                break;
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}