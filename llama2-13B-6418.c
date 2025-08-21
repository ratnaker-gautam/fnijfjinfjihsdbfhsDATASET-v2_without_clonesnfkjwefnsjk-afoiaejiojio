//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define NUM_PAGES 500
#define WORD_COUNT 10000

typedef struct {
    char *title;
    char *author;
    int pages;
    int words;
} book_data_t;

book_data_t books[10];

void init_books() {
    books[0].title = "To Kill a Mockingbird";
    books[0].author = "Harper Lee";
    books[0].pages = 300;
    books[0].words = 5000;

    books[1].title = "Pride and Prejudice";
    books[1].author = "Jane Austen";
    books[1].pages = 400;
    books[1].words = 8000;

    books[2].title = "The Great Gatsby";
    books[2].author = "F. Scott Fitzgerald";
    books[2].pages = 200;
    books[2].words = 4000;

    books[3].title = "The Catcher in the Rye";
    books[3].author = "J.D. Salinger";
    books[3].pages = 250;
    books[3].words = 6000;

    books[4].title = "Moby-Dick";
    books[4].author = "Herman Melville";
    books[4].pages = 600;
    books[4].words = 12000;

    books[5].title = "War and Peace";
    books[5].author = "Leo Tolstoy";
    books[5].pages = 1200;
    books[5].words = 20000;

    books[6].title = "The Count of Monte Cristo";
    books[6].author = "Alexandre Dumas";
    books[6].pages = 500;
    books[6].words = 10000;

    books[7].title = "The Adventures of Huckleberry Finn";
    books[7].author = "Mark Twain";
    books[7].pages = 400;
    books[7].words = 8000;

    books[8].title = "The Scarlet Letter";
    books[8].author = "Nathaniel Hawthorne";
    books[8].pages = 300;
    books[8].words = 6000;

    books[9].title = "The Grapes of Wrath";
    books[9].author = "John Steinbeck";
    books[9].pages = 500;
    books[9].words = 10000;
}

void display_books() {
    for (int i = 0; i < 10; i++) {
        printf("Book %d: %s by %s (%d pages, %d words)\n", i + 1, books[i].title, books[i].author, books[i].pages, books[i].words);
    }
}

void read_book(int book_num) {
    int page = 0;
    int words_read = 0;

    while (page < books[book_num].pages) {
        int word_count = 0;
        char word[20];

        // simulate reading a page
        for (int i = 0; i < books[book_num].pages - page; i++) {
            word_count = rand() % 10 + 1;
            sprintf(word, "%c", 'a' + (rand() % 26));
            words_read++;
        }

        // display the page
        printf("Page %d: %s\n", page + 1, word);

        page++;
    }

    printf("Total words read: %d\n", words_read);
}

int main() {
    srand(time(NULL));

    init_books();
    display_books();

    int book_num = 5; // default to the fifth book

    read_book(book_num);

    return 0;
}