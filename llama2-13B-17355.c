//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define BOOK_COUNT 5
#define CHAPTER_COUNT 5
#define PAGE_COUNT 10

typedef struct {
    char title[50];
    char author[50];
    int pages;
} book_t;

book_t books[BOOK_COUNT] = {
    {"The Great Gatsby", "F. Scott Fitzgerald", 200},
    {"To Kill a Mockingbird", "Harper Lee", 250},
    {"The Catcher in the Rye", "J.D. Salinger", 150},
    {"Pride and Prejudice", "Jane Austen", 200},
    {"The Hitchhiker's Guide to the Galaxy", "Douglas Adams", 100}
};

void display_book(int index) {
    printf("Book: %s, by %s, %d pages\n", books[index].title, books[index].author, books[index].pages);
}

void navigate_to_chapter(int index, int chapter) {
    if (chapter < 1 || chapter > CHAPTER_COUNT) {
        printf("Chapter %d does not exist!\n", chapter);
        return;
    }

    int current_page = 0;
    for (int i = 0; i < chapter; i++) {
        current_page += books[index].pages / CHAPTER_COUNT;
    }

    printf("Current page: %d\n", current_page);
}

void turn_page(int index) {
    int current_page = 0;
    for (int i = 0; i < books[index].pages; i++) {
        if (i % PAGE_COUNT == 0) {
            printf("Page %d\n", i / PAGE_COUNT);
        }
        current_page++;
    }
}

int main() {
    srand(time(NULL));

    int book_index = rand() % BOOK_COUNT;
    int chapter_index = rand() % CHAPTER_COUNT;
    int page_index = rand() % PAGE_COUNT;

    display_book(book_index);
    navigate_to_chapter(book_index, chapter_index);
    turn_page(book_index);

    return 0;
}