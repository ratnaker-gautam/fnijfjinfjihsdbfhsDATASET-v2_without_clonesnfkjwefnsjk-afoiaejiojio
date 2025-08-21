//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PAGES 50
#define MAX_BOOK_SIZE 1024 * 1024 * 50

typedef struct {
    char *name;
    char *author;
    char *description;
    int pages;
    char *content;
} Book;

typedef struct {
    Book current_book;
    int current_page;
} User;

User *users = NULL;

void init_users() {
    users = calloc(1, sizeof(User));
    users->current_book.name = "The Great Gatsby";
    users->current_book.author = "F. Scott Fitzgerald";
    users->current_book.description = "A classic novel set in the roaring twenties.";
    users->current_book.pages = 50;
    users->current_page = 0;
}

void add_book(Book *book) {
    if (users->current_book.name == NULL) {
        users->current_book = *book;
    } else {
        Book *new_book = calloc(1, sizeof(Book));
        *new_book = *book;
        users->current_book.pages += new_book->pages;
        users->current_book.content = realloc(users->current_book.content, users->current_book.pages * sizeof(char));
        memcpy(users->current_book.content + users->current_book.pages * sizeof(char), new_book->content, new_book->pages * sizeof(char));
        free(new_book);
    }
}

void turn_page() {
    if (users->current_page < users->current_book.pages - 1) {
        users->current_page++;
        users->current_book.content[users->current_page * sizeof(char)] = '\n';
    }
}

void display_book() {
    for (int i = 0; i < users->current_book.pages; i++) {
        printf("%c%s", i == users->current_page ? '>' : ' ', users->current_book.content + i * sizeof(char));
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    init_users();

    while (1) {
        int choice;
        printf(" Choose a book to read: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_book(&(Book) {
                    .name = "The Catcher in the Rye",
                    .author = "J.D. Salinger",
                    .description = "A classic coming-of-age story set in the 1950s.",
                    .pages = 20,
                    .content = "I am a catcher in the rye."
                });
                break;

            case 2:
                add_book(&(Book) {
                    .name = "To Kill a Mockingbird",
                    .author = "Harper Lee",
                    .description = "A Pulitzer Prize-winning novel set in the Deep South.",
                    .pages = 30,
                    .content = "I am a mockingbird."
                });
                break;

            case 3:
                turn_page();
                display_book();
                break;

            case 4:
                exit(0);
                break;

            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    }

    return 0;
}