//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_BOOK_NAME_LEN 100
#define MAX_BOOK_AUTHOR_LEN 100
#define MAX_BOOK_CONTENT_LEN 100000

typedef struct {
    char name[MAX_BOOK_NAME_LEN];
    char author[MAX_BOOK_AUTHOR_LEN];
    char content[MAX_BOOK_CONTENT_LEN];
} Book;

int main() {
    int num_books;
    Book books[MAX_BOOKS];

    printf("Enter the number of books: ");
    scanf("%d", &num_books);

    if (num_books > MAX_BOOKS) {
        printf("Error: Too many books.\n");
        return 1;
    }

    for (int i = 0; i < num_books; i++) {
        printf("Enter the name of book %d: ", i+1);
        scanf("%s", books[i].name);

        printf("Enter the author of book %d: ", i+1);
        scanf("%s", books[i].author);

        printf("Enter the content of book %d (press enter to finish):\n", i+1);
        if (fgets(books[i].content, MAX_BOOK_CONTENT_LEN, stdin) == NULL) {
            printf("Error: Invalid content.\n");
            return 1;
        }

        books[i].content[strcspn(books[i].content, "\n")] = '\0';
    }

    printf("Ebook library:\n");
    for (int i = 0; i < num_books; i++) {
        printf("Book %d: %s by %s\n", i+1, books[i].name, books[i].author);
        printf("Content:\n%s\n\n", books[i].content);
    }

    return 0;
}