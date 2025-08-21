//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#include <utime.h>

#define MAX_BOOK_NAME_LENGTH 50
#define MAX_CHAPTER_NAME_LENGTH 20
#define MAX_PAGE_COUNT 1000

typedef struct {
    char *book_name;
    char *chapter_name;
    int page_count;
} Book;

typedef struct {
    Book books[10];
    int current_book;
    int current_chapter;
    int page_number;
} User;

void init_user(User *user) {
    int i;

    for (i = 0; i < 10; i++) {
        user->books[i].book_name = malloc(MAX_BOOK_NAME_LENGTH * sizeof(char));
        user->books[i].chapter_name = malloc(MAX_CHAPTER_NAME_LENGTH * sizeof(char));
        user->books[i].page_count = 0;
    }

    user->current_book = 0;
    user->current_chapter = 0;
    user->page_number = 0;
}

void add_book(User *user, char *book_name, char *chapter_name) {
    int i;

    for (i = 0; i < 10; i++) {
        if (strcmp(user->books[i].book_name, book_name) == 0) {
            break;
        }
    }

    if (i == 10) {
        printf("Error: Too many books!\n");
        return;
    }

    user->books[i].book_name = book_name;
    user->books[i].chapter_name = chapter_name;
    user->books[i].page_count = 0;
}

void add_chapter(User *user, char *chapter_name) {
    int i;

    for (i = 0; i < 10; i++) {
        if (strcmp(user->books[i].chapter_name, chapter_name) == 0) {
            break;
        }
    }

    if (i == 10) {
        printf("Error: Chapter already exists!\n");
        return;
    }

    user->books[i].chapter_name = chapter_name;
    user->books[i].page_count = 0;
}

void read_page(User *user) {
    int i;

    for (i = 0; i < 10; i++) {
        if (user->current_book == i && user->current_chapter == 0) {
            break;
        }
    }

    if (i == 10) {
        printf("Error: No such book or chapter!\n");
        return;
    }

    printf("Page %d of %s (%s)\n", user->page_number, user->books[i].book_name, user->books[i].chapter_name);
    user->page_number++;
}

int main() {
    User user;

    init_user(&user);

    char book_name[MAX_BOOK_NAME_LENGTH];
    char chapter_name[MAX_CHAPTER_NAME_LENGTH];

    printf("Enter book name: ");
    fgets(book_name, MAX_BOOK_NAME_LENGTH, stdin);

    printf("Enter chapter name: ");
    fgets(chapter_name, MAX_CHAPTER_NAME_LENGTH, stdin);

    add_book(&user, book_name, chapter_name);

    while (1) {
        read_page(&user);

        printf("Enter page number (0 to %d): ", user.page_number);
        int page_number = atoi(stdin);

        if (page_number == 0) {
            break;
        }

        user.page_number = page_number;
    }

    return 0;
}