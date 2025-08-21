//Code Llama-13B DATASET v1.0 Category: Ebook reader ; Style: optimized
// ebook_reader.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 10
#define MAX_PAGES 100
#define MAX_BOOK_NAME 20

struct Book {
    char name[MAX_BOOK_NAME];
    char pages[MAX_PAGES][MAX_BOOK_NAME];
};

struct Ebook {
    struct Book books[MAX_BOOKS];
    int num_books;
};

void read_book(struct Ebook* ebook, int book_index, int page_index) {
    printf("Reading page %d of book %s\n", page_index, ebook->books[book_index].pages[page_index]);
}

void add_book(struct Ebook* ebook, char* book_name, char* page_name) {
    if (ebook->num_books < MAX_BOOKS) {
        strcpy(ebook->books[ebook->num_books].name, book_name);
        strcpy(ebook->books[ebook->num_books].pages[0], page_name);
        ebook->num_books++;
    }
}

void remove_book(struct Ebook* ebook, int book_index) {
    if (book_index < ebook->num_books) {
        for (int i = book_index; i < ebook->num_books - 1; i++) {
            strcpy(ebook->books[i].name, ebook->books[i + 1].name);
            for (int j = 0; j < MAX_PAGES; j++) {
                strcpy(ebook->books[i].pages[j], ebook->books[i + 1].pages[j]);
            }
        }
        ebook->num_books--;
    }
}

int main() {
    struct Ebook ebook;
    ebook.num_books = 0;

    add_book(&ebook, "Book 1", "Page 1");
    add_book(&ebook, "Book 2", "Page 2");
    add_book(&ebook, "Book 3", "Page 3");

    read_book(&ebook, 0, 0);
    read_book(&ebook, 1, 1);
    read_book(&ebook, 2, 2);

    remove_book(&ebook, 1);

    read_book(&ebook, 0, 0);
    read_book(&ebook, 1, 1);
    read_book(&ebook, 2, 2);

    return 0;
}