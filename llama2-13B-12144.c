//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_BOOK_SIZE 100000
#define MAX_PAGES 100
#define MIN_WORDS_PER_PAGE 10

typedef struct {
    char title[50];
    char author[50];
    int pages;
    int words_per_page;
    char content[MAX_BOOK_SIZE];
} book_t;

book_t books[5];

void init_books(void);
void add_book(char *title, char *author, int pages, int words_per_page, char *content);
void display_books(void);
void print_book(book_t *book);

int main(void) {
    init_books();

    // Add some books
    add_book("The Great Gatsby", "F. Scott Fitzgerald", 200, 150,
             "In the town of West Egg, Long Island, there lived a man named Gatsby...");
    add_book("To Kill a Mockingbird", "Harper Lee", 300, 180,
             "In the Deep South, during the 1930s, a young girl named Scout Finch...");
    add_book("Pride and Prejudice", "Jane Austen", 400, 220,
             "In the English countryside, during the 19th century, a young woman named Elizabeth Bennet...");

    // Display the books
    display_books();

    return 0;
}

void init_books(void) {
    int i;

    for (i = 0; i < 5; i++) {
        books[i].title[0] = '\0';
        books[i].author[0] = '\0';
        books[i].pages = 0;
        books[i].words_per_page = 0;
        books[i].content[0] = '\0';
    }
}

void add_book(char *title, char *author, int pages, int words_per_page, char *content) {
    int i;

    for (i = 0; i < 5; i++) {
        if (strcmp(books[i].title, title) == 0) {
            // Book already exists, so update its pages and words per page
            books[i].pages += pages;
            books[i].words_per_page += words_per_page;
            break;
        }
    }

    if (i == 5) {
        // Book does not exist, so add a new one
        strcpy(books[i].title, title);
        strcpy(books[i].author, author);
        books[i].pages = pages;
        books[i].words_per_page = words_per_page;
        strcpy(books[i].content, content);
    }
}

void display_books(void) {
    int i;

    for (i = 0; i < 5; i++) {
        print_book(&books[i]);
    }
}

void print_book(book_t *book) {
    int j;

    printf("Book Title: %s\n", book->title);
    printf("Author: %s\n", book->author);
    printf("Pages: %d\n", book->pages);
    printf("Words per Page: %d\n", book->words_per_page);
    printf("Content:\n%s\n", book->content);

    for (j = 0; j < book->pages; j++) {
        int k;

        for (k = 0; k < book->words_per_page; k++) {
            printf(" ");
        }

        printf("%s\n", book->content + j * book->words_per_page);
    }
}