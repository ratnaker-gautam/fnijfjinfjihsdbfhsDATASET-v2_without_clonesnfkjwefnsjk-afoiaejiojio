//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_BOOK_NAME_LEN 100
#define MAX_PAGE_NUM 1000

typedef struct {
    char name[MAX_BOOK_NAME_LEN];
    int page_num;
} book_t;

book_t books[MAX_BOOKS];
int num_books = 0;

void add_book(char* name, int page_num) {
    if (num_books >= MAX_BOOKS) {
        printf("Error: Too many books\n");
        return;
    }
    strcpy(books[num_books].name, name);
    books[num_books].page_num = page_num;
    num_books++;
}

void remove_book(int index) {
    if (index < 0 || index >= num_books) {
        printf("Error: Invalid book index\n");
        return;
    }
    num_books--;
    for (int i = index; i < num_books; i++) {
        strcpy(books[i].name, books[i+1].name);
        books[i].page_num = books[i+1].page_num;
    }
}

void display_books() {
    printf("Books:\n");
    for (int i = 0; i < num_books; i++) {
        printf("%d. %s (%d pages)\n", i+1, books[i].name, books[i].page_num);
    }
}

void read_book(int index) {
    if (index < 0 || index >= num_books) {
        printf("Error: Invalid book index\n");
        return;
    }
    printf("Reading %s...\n", books[index].name);
    for (int i = 1; i <= books[index].page_num; i++) {
        printf("%d\n", i);
    }
}

int main() {
    add_book("The Catcher in the Rye", 277);
    add_book("To Kill a Mockingbird", 281);
    display_books();
    read_book(0);
    remove_book(1);
    display_books();
    return 0;
}