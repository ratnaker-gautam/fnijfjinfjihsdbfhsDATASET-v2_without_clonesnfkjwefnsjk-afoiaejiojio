//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_PAGES 100
#define MAX_TEXT_LENGTH 1000

typedef struct {
    char *title;
    char *author;
    char *text;
} Book;

typedef struct {
    Book books[MAX_PAGES];
    int current_page;
} Ebook;

void init_ebook(Ebook *eb) {
    int i;
    for (i = 0; i < MAX_PAGES; i++) {
        eb->books[i].title = "Untitled";
        eb->books[i].author = "Anonymous";
        eb->books[i].text = "";
    }
    eb->current_page = 0;
}

void add_book(Ebook *eb, char *title, char *author, char *text) {
    int i;
    for (i = 0; i < MAX_PAGES; i++) {
        if (strcmp(eb->books[i].title, title) == 0) {
            break;
        }
    }
    if (i == MAX_PAGES) {
        printf("Error: Maximum number of pages reached\n");
        return;
    }
    strcpy(eb->books[i].title, title);
    strcpy(eb->books[i].author, author);
    strcpy(eb->books[i].text, text);
}

void next_page(Ebook *eb) {
    if (eb->current_page < MAX_PAGES - 1) {
        eb->current_page++;
    }
}

void display_book(Ebook *eb) {
    printf("Title: %s\n", eb->books[eb->current_page].title);
    printf("Author: %s\n", eb->books[eb->current_page].author);
    printf("Text: %s\n", eb->books[eb->current_page].text);
}

int main() {
    Ebook eb;
    init_ebook(&eb);

    char title[100];
    char author[100];
    char text[1000];

    printf("Enter title: ");
    fgets(title, 100, stdin);
    printf("Enter author: ");
    fgets(author, 100, stdin);
    printf("Enter text (%d characters max): ", MAX_TEXT_LENGTH);
    fgets(text, 1000, stdin);

    add_book(&eb, title, author, text);

    while (1) {
        display_book(&eb);
        next_page(&eb);
        if (eb.current_page >= MAX_PAGES) {
            break;
        }
    }

    return 0;
}