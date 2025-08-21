//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_BOOK_NAME 50
#define MAX_AUTHOR_NAME 25
#define MAX_PAGES 1000

typedef struct {
    char name[MAX_BOOK_NAME];
    char author[MAX_AUTHOR_NAME];
    int pages;
} book_t;

book_t current_book;

void init_book(void) {
    current_book.name[0] = '\0';
    current_book.author[0] = '\0';
    current_book.pages = 0;
}

void add_page(int page_num) {
    current_book.pages++;
    printf("Page %d added to current book\n", page_num);
}

void next_page(void) {
    if (current_book.pages > 0) {
        current_book.pages--;
        printf("Page %d turned\n", current_book.pages);
    } else {
        printf("No more pages left in current book\n");
    }
}

void prev_page(void) {
    if (current_book.pages > 0) {
        current_book.pages--;
        printf("Page %d turned back\n", current_book.pages);
    } else {
        printf("No more pages left in current book\n");
    }
}

void set_book(const char *book_name, const char *author_name) {
    strcpy(current_book.name, book_name);
    strcpy(current_book.author, author_name);
}

void display_book(void) {
    printf("Current book: %s by %s\n", current_book.name, current_book.author);
}

int main(void) {
    srand(time(NULL));

    init_book();

    while (1) {
        int page_num = rand() % MAX_PAGES + 1;

        add_page(page_num);

        if (page_num == 1) {
            set_book("The Great Gatsby", "F. Scott Fitzgerald");
        } else if (page_num == MAX_PAGES) {
            set_book("To Kill a Mockingbird", "Harper Lee");
        } else {
            set_book("The Catcher in the Rye", "J.D. Salinger");
        }

        display_book();

        if (current_book.pages == 0) {
            break;
        }

        next_page();
    }

    return 0;
}