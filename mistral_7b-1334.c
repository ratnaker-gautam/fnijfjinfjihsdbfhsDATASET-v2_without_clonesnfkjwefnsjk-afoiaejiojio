//MISTRAL-7B DATASET v1.0 Category: Ebook reader ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOK_SIZE 100000
#define LINE_LENGTH 256

typedef struct {
    char title[LINE_LENGTH];
    char author[LINE_LENGTH];
    char content[MAX_BOOK_SIZE];
} Book;

void print_book(const Book* book) {
    printf("Title: %s\n", book->title);
    printf("Author: %s\n", book->author);
    printf("\nContent:\n");

    char line[LINE_LENGTH];
    int position = 0;
    while (position < strlen(book->content)) {
        int len = strlen(strchr(book->content + position, '\n')) + position;
        strncpy(line, book->content + position, len - position);
        line[len - position] = '\0';
        position += len;
        printf("%s\n", line);
    }
}

int main() {
    Book my_book = {"The Great Gatsby", "F. Scott Fitzgerald", ""};
    char command[LINE_LENGTH];

    while (1) {
        printf("\nSSyncReader - Type 'load' to load a book, 'print' to print a book, or 'exit' to quit: ");
        scanf("%s", command);

        if (strcmp(command, "load") == 0) {
            printf("Enter title: ");
            scanf("%s", my_book.title);
            printf("Enter author: ");
            scanf("%s", my_book.author);
            printf("Enter content (type 'done' when finished):\n");

            char line[LINE_LENGTH];
            int position = 0;

            while (1) {
                scanf("%s", line);
                if (strcmp(line, "done") == 0)
                    break;

                strcat(my_book.content, line);
                strcat(my_book.content, "\n");
            }
        } else if (strcmp(command, "print") == 0) {
            print_book(&my_book);
        } else if (strcmp(command, "exit") == 0) {
            break;
        } else {
            printf("Invalid command!\n");
        }
    }

    return 0;
}